"""Fast offline checks, including on systems without Metal or FFmpeg."""

import hashlib
import json
import sys
import tempfile
import unittest
from pathlib import Path
from unittest import mock

sys.path.insert(0, str(Path(__file__).resolve().parents[1] / "tools"))
import assets
import render
import timeline


class TimelineTests(unittest.TestCase):
    def test_edit_covers_every_frame_once(self):
        self.assertEqual(len(timeline.SHOTS), 21)
        self.assertEqual(len({s.name for s in timeline.SHOTS}), 21)
        self.assertEqual((timeline.FRAMES, timeline.FPS), (2572, 24))
        for quality in timeline.PRESETS:
            with self.subTest(preset=quality):
                frames = []
                for shot in timeline.selection():
                    for take in timeline.passes(shot, quality):
                        self.assertLess(take.start, take.stop)
                        self.assertGreater(take.shutter, 0)
                        self.assertEqual(take.samples % take.shutter, 0)
                        frames.extend(range(take.start, take.stop))
                self.assertEqual(frames, list(range(2572)))

    def test_partial_shots_and_shutter_breaks(self):
        selected = timeline.selection(612, 616)
        self.assertEqual([shot.name for shot in selected], ["agra", "jaipur"])
        spans = [
            (part.start, part.stop, part.shutter)
            for s in selected
            for part in timeline.passes(s, "master")
        ]
        self.assertEqual(
            spans, [(612, 613, 192), (613, 614, 96), (614, 615, 96), (615, 616, 192)]
        )

    def test_boundary_conditions(self):
        for start, stop in ((-1, 5), (12, 12), (14, 12), (2571, 2573)):
            with self.assertRaises(ValueError):
                timeline.selection(start, stop)
        self.assertEqual(timeline.selection(0, 1)[0].name, "peacock")
        self.assertEqual(timeline.selection(2571, 2572)[0].name, "india")

    def test_canvas_and_padding(self):
        for preset in timeline.PRESETS.values():
            self.assertEqual(preset.width * 67, preset.height * 160)
            canvas = preset.width * 9 // 16
            self.assertGreater(canvas, preset.height)
            self.assertEqual((canvas - preset.height) % 4, 0)


class InputTests(unittest.TestCase):
    def test_pinned_sources_and_licenses(self):
        inputs = json.loads(assets.CATALOGUE.read_text())
        tiles = {f"tiles/5_{i}_{j}.png" for i in range(21, 25) for j in range(12, 16)}
        tiles.update(f"tiles/10_{i}_{j}.png" for i in range(732, 734) for j in range(408, 410))
        self.assertEqual({k for k in inputs if k.startswith("tiles/")}, tiles)
        self.assertEqual(len([p for p in inputs if p.endswith(".ttf")]), 8)
        for name, entry in inputs.items():
            self.assertRegex(entry["sha256"], r"^[0-9a-f]{64}$")
            if name not in tiles:
                self.assertRegex(
                    entry["url"],
                    r"^https://raw\.githubusercontent\.com/[^/]+/[^/]+/[0-9a-f]{40}/",
                )
            if name.endswith(".ttf"):
                self.assertIn(str(Path(name).with_name("OFL.txt")), inputs)

    def test_offline_inputs_and_corruption(self):
        with (
            tempfile.TemporaryDirectory() as temp,
            mock.patch.object(assets, "INPUTS", Path(temp)),
            mock.patch.object(assets.subprocess, "run") as curl,
        ):
            path = Path(temp) / "example"
            path.write_bytes(b"known")
            entry = {
                "url": "https://s3.amazonaws.com/example",
                "sha256": hashlib.sha256(b"known").hexdigest(),
            }
            assets.fetch("example", entry, offline=True)
            path.write_bytes(b"truncated")
            with self.assertRaisesRegex(ValueError, "Missing or changed"):
                assets.fetch("example", entry, offline=True)
            curl.assert_not_called()
            # A successful request with an unexpected response must not replace the old file.
            with self.assertRaisesRegex(ValueError, "Checksum mismatch"):
                assets.fetch("example", entry)
            self.assertEqual(path.read_bytes(), b"truncated")

    def test_rejects_unsafe_manifest_locations(self):
        cases = [
            ("../bad", "https://s3.amazonaws.com/bad"),
            ("ok", "file:///bad"),
            ("ok", "https://example.org/bad"),
        ]
        for name, url in cases:
            with self.assertRaisesRegex(ValueError, "Invalid input"):
                assets.fetch(name, {"url": url, "sha256": "0" * 64}, offline=True)

    def test_generated_file_check(self):
        with (
            tempfile.TemporaryDirectory() as temp,
            mock.patch.object(assets, "ASSETS", Path(temp)),
        ):
            files = {}
            for name in assets.OUTPUTS:
                part = Path(temp) / name
                part.write_bytes(name.encode())
                files[name] = assets.sha256(part)
            (Path(temp) / "checksums.json").write_text(json.dumps({"files": files}))
            self.assertEqual(len(assets.verify()), 64)
            (Path(temp) / "letters.bin").write_bytes(b"wrong")
            with self.assertRaisesRegex(ValueError, "letters.bin"):
                assets.verify()


class MediaTests(unittest.TestCase):
    def test_rejects_extra_tracks_dropped_frames_and_bad_color(self):
        stream = dict(
            width=640,
            height=268,
            codec_type="video",
            codec_tag_string="avc1",
            pix_fmt="yuv420p",
            color_range="tv",
            color_space="bt709",
            color_transfer="bt709",
            color_primaries="bt709",
            sample_aspect_ratio="1:1",
            avg_frame_rate="24/1",
            start_pts=0,
            duration_ts=2000,
            time_base="1/24000",
            nb_frames="2",
        )
        packets = [dict(pts=n, dts=n, duration=1000, flags="K__") for n in (0, 1000)]
        with mock.patch.object(render.sp, "check_output") as probe:

            def check(streams, packets):
                probe.return_value = json.dumps(dict(streams=streams, packets=packets))
                render.video_info(Path("test.mp4"), (640, 268), 2, False)

            check([stream], packets)
            with self.assertRaises(ValueError):
                check([stream, {"codec_type": "audio"}], packets)
            with self.assertRaises(ValueError):
                check([stream], packets[:1])
            with self.assertRaises(ValueError):
                check([stream], [packets[0], dict(packets[1], pts=0)])
            with self.assertRaises(ValueError):
                check([dict(stream, color_transfer="unknown")], packets)


if __name__ == "__main__":
    unittest.main()

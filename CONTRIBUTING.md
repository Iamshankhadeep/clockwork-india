# Contributing

A useful change is easy to see in a single shot. Include the command and frame numbers you used to check it.

1. Locate the camera and model in the [shot guide](docs/guide.md). Run `make demo FRAME=575` or use `make setup` for a scene that needs the map or lettering.
2. Change the model, lighting or camera and render the same frame again. For a moving part, also check the first and last frames of the shot and the cut into the following shot.
3. Run `make test`. On a supported Mac, run `make check` after setup. For encoding changes, try a clip that crosses a cut, such as `python3 tools/render.py movie --start 610 --stop 619 --clockwise`.
4. Describe the change, its visual effect and your test environment in the pull request. Mention any tests you could not run.

Use the existing formatting in `.clang-format` and `ruff.toml`. Keep the header include order intact. The scene files compile together as one translation unit.

Keep downloaded inputs, generated geometry, logs, local paths, movies, sound and font files out of commits. A new external input needs a stable source URL, checksum, license and credit in [CREDITS.md](CREDITS.md). Contributions to the code and procedural models use the project's [MIT license](LICENSE).

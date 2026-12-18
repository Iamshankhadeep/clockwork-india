CXX := xcrun clang++
CXXFLAGS := -std=c++17 -O3 -Wall -Wextra -fobjc-arc -Wno-c++11-narrowing
FRAMEWORKS := -framework Foundation -framework Metal -framework CoreGraphics -framework ImageIO
PYTHON ?= python3
FRAME ?= 575
FONT_SET ?= open
RENDERER := build/clockwork
VENV := .venv/bin/python

.PHONY: all demo study frame setup assets test check film sample covers master

all: $(RENDERER)

$(RENDERER): src/renderer.mm $(wildcard src/*.h) Makefile
	@mkdir -p build
	$(CXX) $(CXXFLAGS) src/renderer.mm $(FRAMEWORKS) -o $@.tmp
	@mv $@.tmp $@

demo: $(RENDERER)
	@$(RENDERER) demo 1600 670 64 "$(FRAME)" - 1 > build/demo.tmp && mv build/demo.tmp build/demo.png
	@echo "Wrote build/demo.png"

study: $(RENDERER)
	@$(RENDERER) study 1600 670 96 "$(FRAME)" - 1 > build/study.tmp && mv build/study.tmp build/study.png
	@echo "Wrote build/study.png"

.venv/.packages: requirements.txt
	@$(PYTHON) -c 'import sys; sys.exit(0 if sys.version_info >= (3, 10) else "Setup needs Python 3.10+ (try make setup PYTHON=python3.12)")'
	$(PYTHON) -m venv .venv
	$(VENV) -m pip install --disable-pip-version-check -r requirements.txt
	@touch $@

assets: .venv/.packages
	$(VENV) tools/assets.py --fonts "$(FONT_SET)"

setup: $(RENDERER) assets

.PHONY: ready
ready: $(RENDERER)
	@test -x $(VENV) || { echo "Run make setup first."; exit 1; }

frame: ready
	$(VENV) tools/render.py frame "$(FRAME)"

sample: ready
	$(VENV) tools/render.py movie --preset preview --start 886 --stop 934

film: ready
	$(VENV) tools/render.py movie --preset draft

master: ready
	$(VENV) tools/render.py movie --preset master --clockwise

SAMPLES ?= 64
covers: ready
	$(VENV) tools/render.py covers --samples "$(SAMPLES)"

test:
	$(PYTHON) -m unittest discover -s tests -v

check: test ready
	$(VENV) tests/smoke.py

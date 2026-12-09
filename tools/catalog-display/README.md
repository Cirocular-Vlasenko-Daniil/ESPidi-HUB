# Dual-display catalog builds

The four patches apply to the exact upstream commits in `web/catalog/catalog.json` (`source` and `displayBuild.commit`). Each only initializes the legacy 32-row viewport after the sketch initializes the SSD1306; the instrument and audio/MIDI code are unchanged.

Checkout that commit, apply the corresponding patch with `git apply`, and compile the sketch from its espidi.json using Arduino-ESP32 3.3.0, ESP32C3 / FlashMode=dio, SDK 0.2, Adafruit SSD1306 2.5.17, GFX 1.13.0 and BusIO 1.17.4 (MIDI Library 5.0.2 for espidi_ex). The template is built from this tree and needs no patch. Copy the app-only BIN, not a merged image, into the catalog and run `python3 tools/update_catalog.py --offline`, then `python3 tools/gen_web_vectors.py`. Catalog refresh keeps the dual-display build only for its exact upstream digest. New upstream releases sync normally and are not marked dual-display until rebuilt.

Trajectories 0.7 and 0.8 beta use Arduino-ESP32 3.3.12 and Adafruit GFX 1.12.6 with the same DIO setting, SDK, SSD1306 and BusIO versions.

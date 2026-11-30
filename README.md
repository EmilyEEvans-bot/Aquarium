# 🐠 Aquarium

A desktop aquarium simulation written in **C++17** with **wxWidgets**. Add fish from the menu, watch them swim, drag them around, and save or load your aquarium to a file.

## Features

- **Animated fish**: three species, each with its own swimming behavior
- **Drag and drop**: click and drag any item to reposition it; the grabbed item moves to the front
- **Save / load**: store the aquarium as a `.aqua` XML file and reopen it later
- **Transparency-aware hit testing**: clicks only register on the visible pixels of an image, not its transparent background
- **Smooth rendering**: double-buffered painting driven by a timer (~30 ms frames), with time-based movement so speed is independent of frame rate

### Fish species

| Species | Image | Behavior |
|---------|-------|----------|
| **Angel fish** | `angelfish.png` | Swims at a random speed and bounces off the aquarium walls, mirroring its image when it turns around |
| **Beta fish** | `beta.png` | Swims fast vertically, bouncing off the top and bottom, and wraps around from one side of the tank to the other |
| **Queen fish** | `queen.png` | Bounces like the angel fish but with a sinusoidal wobble in its vertical movement |

Each fish starts with a random horizontal and vertical speed between 20 and 50 pixels per second (the Beta fish's vertical speed is fixed at 80).

### Menu and shortcuts

| Menu | Item | Shortcut |
|------|------|----------|
| File | Open File... | `Ctrl-F` |
| File | Save As... | `Ctrl-S` |
| File | Exit | `Alt-X` |
| Add Fish | Beta Fish / Angel Fish / Queen Fish | n/a |
| Help | About | `F1` |

## Project structure

```
Aquarium/
├── CMakeLists.txt          # Top-level build: executable, wxWidgets setup, image copy
├── main.cpp                # Application entry point (wxIMPLEMENT_APP)
├── AquariumApp.{h,cpp}     # wxApp subclass; creates and shows the main frame
├── pch.h                   # Precompiled header
├── images/                 # Background and sprite images (copied to the build dir)
├── Tests/                  # Unit tests
└── AquariumLib/            # Static library with all of the application logic
    ├── MainFrame.{h,cpp}       # Top-level window, menus, and status bar
    ├── AquariumView.{h,cpp}    # Drawing surface; handles mouse, timer, and menu events
    ├── Aquarium.{h,cpp}        # The aquarium model: items, background, save/load
    ├── Item.{h,cpp}            # Base class for everything in the tank
    ├── Fish.{h,cpp}            # Base class for fish: speed, movement, wall bouncing
    ├── FishAngel.{h,cpp}       # Angel fish
    ├── FishBeta.{h,cpp}        # Beta fish
    ├── FishQueen.{h,cpp}       # Queen fish
    ├── DecorCastle.{h,cpp}     # Decorative castle
    └── ids.h                   # Menu ID constants
```

### Class design

```
Item                      (position, image, drawing, hit testing, XML save/load)
├── Fish                  (speed, per-frame movement, wall bouncing)
│   ├── FishAngel
│   ├── FishBeta          (overrides Update: vertical bounce, horizontal wrap)
│   └── FishQueen         (overrides Update: sine-wave wobble)
└── DecorCastle           (static decoration)
```

- `Aquarium` owns a `std::vector<std::shared_ptr<Item>>` and a seeded `std::mt19937` random generator. Items are drawn in vector order, so the last item is on top.
- `AquariumView` is a `wxWindow` that forwards events to the `Aquarium`. On every paint it computes the elapsed time with a `wxStopWatch` and calls `Aquarium::Update(elapsed)`.
- Each `Item` subclass is responsible for writing its own `type` attribute when saving. `Aquarium::XmlItem` uses that attribute to construct the right class when loading.

## Building

### Requirements

- A C++17 compiler
- [CMake](https://cmake.org/) 4.3 or newer (as set in `CMakeLists.txt`)
- [wxWidgets](https://www.wxwidgets.org/) with the `core`, `base`, `xrc`, `html`, and `xml` components

### Steps

```bash
git clone <your-repo-url>
cd Aquarium
mkdir build && cd build
cmake ..
cmake --build .
```

The build copies the `images/` folder next to the executable. The program loads images using relative paths (e.g. `images/beta.png`), so **run it from the directory that contains the `images/` folder** (the build directory).

```bash
./Aquarium
```

### Required images

The following files must exist in `images/`:

- `background1.png`
- `angelfish.png`
- `beta.png`
- `queen.png`
- `castle.png`

## Save file format

Aquariums are saved as plain XML with an `aqua` root element and one `item` element per object:

```xml
<aqua>
  <item x="200" y="200" speedx="31.4" speedy="42.7" type="angel"/>
  <item x="350" y="120" type="castle"/>
</aqua>
```

Supported `type` values are `beta`, `angel`, `queen`, and `castle`.

## Work in progress

A few pieces are implemented but not yet wired up:

- **Castle decoration**: `DecorCastle` exists and can be saved and loaded, but there is no menu item to add one yet.
- **Double-click "pull" effect**: `Aquarium::DoubleClick` moves every item toward the double-clicked item, but no item type overrides `DCHitTest` yet, so the effect is never triggered. `ids.h` also reserves IDs for fish that haven't been added (Nemo, Carp, Magnemo).
- **Loading fish speed**: speeds are written to the save file, but `Item::XmlLoad` currently restores only position, so loaded fish get new random speeds.

## Author

Emily Evans

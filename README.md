# Radars See All (Mercer Spheres & Somersloops Map Markers) - Pure Blueprint Mod

This mod gives **Radar Towers** in Satisfactory 1.0+ the ability to scan for **Mercer Spheres** and **Somersloops** and pinpoint their exact locations with custom icons on your in-game map.

> [!NOTE]
> **Pure Blueprint Mod**: This mod requires **NO Visual Studio 2022** or C++ compilers installed. It compiles 100% inside Unreal Engine 5 using SML (Satisfactory Mod Loader v3.8+).

---

## Features

- 🛰️ **Radar Tower Integration**: Operates automatically when a Radar Tower is built and powered.
- 🔮 **Mercer Sphere Pins**: Displays purple collectible markers on the map for uncollected Mercer Spheres within range.
- 🌀 **Somersloop Pins**: Displays blue collectible markers on the map for uncollected Somersloops within range.
- 🧹 **Automatic Cleanup**: Removes map markers automatically as soon as you pick up the sphere/sloop.

---

## Mod Directory Structure

```
Radars See All/
├── RadarsSeeAll.uplugin              # SML plugin manifest (Modules: [])
├── README.md                         # Instructions & Guide
├── BLUEPRINT_GUIDE.md                # Node graph logic guide
└── Content/                          # Blueprint assets & map icons
    ├── RootModule.json               # Mod entry point definition
    ├── Icons/
    │   ├── MercerSphere.png          # Mercer Sphere map icon asset
    │   └── Somersloop.png            # Somersloop map icon asset
    └── BP_RadarsSeeAllGameWorldModule.uasset
```

---

## How to Build & Install

1. Copy this `Radars See All` folder into your Satisfactory Starter Project's `Mods/` directory:
   `SatisfactoryModLoader/Mods/RadarsSeeAll/`
2. Open the project in **Unreal Engine 5.3**.
3. In the top toolbar, click **Alpakit** to compile and package your Pure Blueprint mod directly into your Satisfactory game installation!

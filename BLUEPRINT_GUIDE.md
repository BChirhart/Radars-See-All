# BP_RadarsSeeAllGameWorldModule - Pure Blueprint Implementation Guide

This document outlines the node graph logic for building the **Pure Blueprint Mod** version of **Radars See All** inside Unreal Engine 5 using SML (Satisfactory Mod Loader v3.8+).

---

## Overview

- **Class Parent**: `UGameWorldModule` (SML Base Class)
- **Asset Name**: `BP_RadarsSeeAllGameWorldModule`
- **Location**: `Mods/RadarsSeeAll/Content/BP_RadarsSeeAllGameWorldModule`

---

## Blueprint Event Graph Logic

```
   [Event InitGameWorld]
             |
             v
   [Set Timer by Event] ---- (3.0s Looping) ----> [Custom Event: ScanCollectibles]
                                                               |
                                                               v
                                                    [Get All Actors of Class]
                                                     (Target: BP_RadarTower)
                                                               |
                                                               v
                                                      [For Each Loop]
                                                               |
                                                               v
                                                      [Branch: HasPower?]
                                                               |
                                                     (True)    v
                                                 [Get Radar Radius] (100,000 UU)
                                                               |
                                                               v
                                                    [Get All Collectibles]
                                                 (BP_MercerSphere / BP_Somersloop)
                                                               |
                                                               v
                                                      [Distance Check]
                                                    (Distance <= Radius)
                                                               |
                                                     (True)    v
                                              [AFGActorRepresentationManager]
                                                   -> AddRepresentation()
                                            (Set Custom Texture: Mercer / Somersloop)
```

---

## Detailed Blueprint Nodes

### Step 1: Timer Setup (`Event InitGameWorld`)
1. Right-click Event Graph -> Add **`Event Init Game World`** (override from `GameWorldModule`).
2. Drag out Execution Wire -> Add **`Set Timer by Event`**.
3. Set **Time**: `3.0` seconds, Check **Looping**: `True`.
4. Connect Event Pin to a new Custom Event named **`ScanCollectibles`**.

### Step 2: Query Active Powered Radar Towers
1. From `ScanCollectibles`, call **`Get All Actors of Class`** with `Actor Class` set to `BP_RadarTower`.
2. Connect Out Actors to a **`For Each Loop`**.
3. Inside Loop: Drag Array Element pin -> Cast to `BP_RadarTower` (or call `Has Power`).
4. Add a **`Branch`** node checking `Has Power == True`.

### Step 3: Radius Overlap Check for Mercer Spheres & Somersloops
1. If `Has Power` is True, call `Get Radar Radius` on the Radar Tower actor.
2. Call **`Get All Actors of Class`** for `BP_MercerSphere_C` and `BP_Somersloop_C`.
3. Loop over all collectibles and calculate distance:
   - `Get Distance To` (Target: Collectible, Other: Radar Tower).
   - `Branch`: `Distance <= Radar Radius`.

### Step 4: Map Pin Creation & Cleanup
1. If collectible is within range:
   - Get **`AFGActorRepresentationManager`** (Subsystem).
   - Call **`Add Representation`** with `Representation Type` = `RT_MapMarker`.
   - Call **`Set Custom Texture`** pointing to `/RadarsSeeAll/Icons/MercerSphere.png` or `/RadarsSeeAll/Icons/Somersloop.png`.
2. If a collectible actor is destroyed (picked up by the player) or out of radar range:
   - Call **`Remove Representation`** to remove its pin from the map.

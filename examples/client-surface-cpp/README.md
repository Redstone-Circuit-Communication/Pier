# SurfaceProbe

This client mod draws one 256 × 120 RGBA image on `start_screen` using only
`abi.h`. Click **TAP** to change its color and increment the counter. Click
the landscape or release a drag outside the button to leave the image alone.
**X** hides the surface. Disable the mod to stop its worker and destroy it.

## Try it

Build Pier for the client, then run the following from the Pier repository root
in an x64 Visual Studio developer command prompt:

```bat
if not exist build mkdir build
if not exist bin\SurfaceProbe mkdir bin\SurfaceProbe
cl /nologo /std:c++20 /EHsc /MD /O2 /LD /utf-8 /Ipackages\pier-abi\include examples\client-surface-cpp\src\Main.cpp /Fobuild\SurfaceProbe.obj /Febin\SurfaceProbe\SurfaceProbe.dll /link /IMPLIB:build\SurfaceProbe.lib
copy /y examples\client-surface-cpp\manifest.json bin\SurfaceProbe\
```

Copy `bin\Pier` and `bin\SurfaceProbe` into the test client's `mods` directory.
The card should appear at the top left of the main menu. No world is needed.

## Coordinate check

- The card occupies `(12, 12)` to `(140, 72)` in logical GUI units. Its right
  and bottom edges are excluded. The game supplies the GUI scale.
- At scale 2, client pixel `(204, 110)` maps to image pixel `(180, 86)`:
  subtract the logical origin after dividing by the GUI scale, then multiply
  by the ratio of image size to rectangle size. `hit()` runs in the mod.
- `client_surface_present` copies the image. The worker can immediately reuse
  its pixel buffer. Each pointer event carries the ID of the drawn frame, not
  necessarily the last one submitted. Polling does not need a world tick.
- Only the free mouse is interactive. This example does not unlock gameplay
  input, create a separate window or use a browser.

Run the pixel, geometry and event queue checks without starting the game:

```bat
cl /nologo /std:c++20 /EHsc /Ipackages\pier-abi\include tools\tests\client_surface.cpp /Fobuild\client_surface.obj /Febuild\client_surface.exe
build\client_surface.exe
```

# Additional asset format support

This folder contains the model-conversion entry point for the Zero Hour asset
pipeline. It is intentionally separate from the game's runtime code.

## Runtime image formats

The existing W3D texture path remains in place. In addition to its existing
TGA and DDS handling, the texture loader can read:

- PNG
- JPG / JPEG
- BMP
- PSD
- GIF (first frame)
- PPM / PGM / PNM

The decoder reads through the game's file factory, so the same path lookup used
for ordinary game assets and MIX archive assets is retained. The decoded data is
converted to the legacy BGRA8 texture representation before it reaches Direct3D.

## Model source formats

The Zero Hour runtime asset manager loads Westwood W3D chunks; it does not
directly interpret arbitrary FBX, OBJ, glTF, or Blender project files. The
supported workflow is to import those authoring formats in Blender and export a
W3D file before the game loads the model.

The conversion script accepts:

- `.blend`
- `.fbx`
- `.obj`
- `.gltf` / `.glb`
- `.stl` and `.ply` when the installed Blender version exposes the matching
  import operator
- `.3ds` and `.dae` when the corresponding importer is installed

Install Blender and the [OpenSAGE Blender W3D add-on](https://github.com/OpenSAGE/OpenSAGE.BlenderPlugin)
(the add-on provides W3D/W3X import/export). Then run from a command prompt:

```text
blender --background --python GeneralsMD/Code/Tools/AssetPipeline/convert_to_w3d.py -- input.fbx output.w3d
```

The same command works with `.blend`, `.obj`, `.gltf`, and `.glb` inputs. Use
`--mode M` for a single mesh or `--mode HM` for a hierarchical model. The
output is W3D, so the existing runtime W3D loader remains the model-loading
path.

The Blender add-on is a separate third-party dependency and is not copied into
this repository. It is distributed by OpenSAGE under its own license; review
its license and compatibility notes before installing it.

## Compatibility guarantees

- DDS decoding and compressed-texture handling are unchanged.
- The original TGA decoder remains the fallback for TGA files.
- W3D model loading and chunk interpretation are unchanged.
- New image decoding is isolated in `imageassetdecoder.cpp`.

#!/usr/bin/env python3
"""Convert common 3D source assets to the game's W3D runtime format.

Run with:
    blender --background --python convert_to_w3d.py -- input.fbx output.w3d

The OpenSAGE W3D Blender add-on must be installed and enabled in Blender.
"""

import argparse
import os
import sys

import bpy


def cli_arguments():
    try:
        separator = sys.argv.index("--")
    except ValueError:
        return []
    return sys.argv[separator + 1:]


def clear_current_scene():
    for obj in list(bpy.data.objects):
        bpy.data.objects.remove(obj, do_unlink=True)


def import_blend_file(source_path):
    with bpy.data.libraries.load(source_path, link=False) as (source, target):
        target.objects = list(source.objects)

    imported_count = 0
    scene_collection = bpy.context.scene.collection
    for obj in target.objects:
        if obj is not None:
            scene_collection.objects.link(obj)
            imported_count += 1

    if imported_count == 0:
        raise RuntimeError("The .blend file contains no importable objects.")


def find_operator(candidates):
    for category, name in candidates:
        namespace = getattr(bpy.ops, category, None)
        if namespace is None:
            continue
        operator = getattr(namespace, name, None)
        if operator is not None:
            return operator
    return None


def import_with_operator(source_path, candidates):
    operator = find_operator(candidates)
    if operator is None:
        names = ", ".join("%s.%s" % pair for pair in candidates)
        raise RuntimeError(
            "No Blender importer is available for this format. Tried: %s" % names
        )

    result = operator(filepath=source_path)
    if "FINISHED" not in result:
        raise RuntimeError("Blender did not finish importing: %s" % source_path)


def import_source_asset(source_path):
    extension = os.path.splitext(source_path)[1].lower()

    if extension == ".blend":
        import_blend_file(source_path)
    elif extension == ".fbx":
        import_with_operator(source_path, [
            ("import_scene", "fbx"),
        ])
    elif extension in (".gltf", ".glb"):
        import_with_operator(source_path, [
            ("import_scene", "gltf"),
        ])
    elif extension == ".obj":
        import_with_operator(source_path, [
            ("wm", "obj_import"),
            ("import_scene", "obj"),
        ])
    elif extension == ".stl":
        import_with_operator(source_path, [
            ("wm", "stl_import"),
            ("import_mesh", "stl"),
        ])
    elif extension == ".ply":
        import_with_operator(source_path, [
            ("wm", "ply_import"),
            ("import_mesh", "ply"),
        ])
    elif extension == ".3ds":
        import_with_operator(source_path, [
            ("import_scene", "max3ds"),
        ])
    elif extension == ".dae":
        import_with_operator(source_path, [
            ("wm", "collada_import"),
        ])
    else:
        raise RuntimeError("Unsupported model source extension: %s" % extension)


def enable_w3d_addon():
    # The operator is already registered when the add-on is enabled. Try its
    # legacy package name first; Blender 4.2+ may install it as an extension.
    if hasattr(bpy.ops, "export_mesh") and hasattr(
        bpy.ops.export_mesh, "westwood_w3d"
    ):
        return

    for module_name in (
        "io_mesh_w3d",
        "bl_ext.user_default.io_mesh_w3d",
    ):
        try:
            bpy.ops.preferences.addon_enable(module=module_name)
        except Exception:
            pass

        if hasattr(bpy.ops, "export_mesh") and hasattr(
            bpy.ops.export_mesh, "westwood_w3d"
        ):
            return

    raise RuntimeError(
        "The OpenSAGE W3D Blender add-on is not installed or enabled. "
        "Install io_mesh_w3d from OpenSAGE.BlenderPlugin and retry."
    )


def main():
    parser = argparse.ArgumentParser(
        description="Import a 3D asset and export it as a Westwood W3D file."
    )
    parser.add_argument("source", help="Input .blend/.fbx/.obj/.gltf/.glb file")
    parser.add_argument("output", help="Output .w3d file")
    parser.add_argument(
        "--mode",
        choices=("M", "HM", "HAM", "H", "A"),
        default="HM",
        help="W3D export mode (default: HM)",
    )
    args = parser.parse_args(cli_arguments())

    source_path = os.path.abspath(args.source)
    output_path = os.path.abspath(args.output)

    if not os.path.isfile(source_path):
        raise RuntimeError("Input file does not exist: %s" % source_path)
    if os.path.splitext(output_path)[1].lower() != ".w3d":
        raise RuntimeError("Output filename must end in .w3d")

    clear_current_scene()
    import_source_asset(source_path)
    bpy.context.view_layer.update()
    enable_w3d_addon()

    result = bpy.ops.export_mesh.westwood_w3d(
        filepath=output_path,
        file_format="W3D",
        export_mode=args.mode,
        use_existing_skeleton=False,
        animation_compression="U",
        individual_files=False,
        create_texture_xmls=False,
        force_vertex_materials=False,
    )

    if "FINISHED" not in result or not os.path.isfile(output_path):
        raise RuntimeError("W3D export did not create the requested output.")

    print("W3D asset exported: %s" % output_path)


if __name__ == "__main__":
    try:
        main()
    except Exception as error:
        print("Asset conversion failed: %s" % error, file=sys.stderr)
        raise

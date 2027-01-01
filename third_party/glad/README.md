# glad (OpenGL loader)

Generated with glad2 (`pip install glad2`) using:

    glad --api gl:core=4.5 --extensions GL_EXT_texture_filter_anisotropic --out-path out c --loader

then `out/include` and `out/src` were copied here. To change the OpenGL version
or add an extension, re-run the command with different options and replace the files.
Check the headers for the license text of the generated code.

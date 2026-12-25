set(VCPKG_TARGET_ARCHITECTURE x64)
set(VCPKG_CRT_LINKAGE dynamic)
set(VCPKG_LIBRARY_LINKAGE dynamic)
# Name the PDB without its folder, so the build PC's paths stay out of the DLLs.
set(VCPKG_LINKER_FLAGS "/PDBALTPATH:%_PDB%")

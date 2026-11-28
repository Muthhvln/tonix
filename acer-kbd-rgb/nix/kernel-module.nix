{ lib, stdenv, kernel }:

stdenv.mkDerivation {
  pname = "acer-kbd-rgb-kmod";
  version = "0.1.0";

  src = ../kernel;

  nativeBuildInputs = kernel.moduleBuildDependencies;

  makeFlags = [ "KERNELRELEASE=${kernel.modDirVersion}" ];
  buildPhase = ''
    make -C ${kernel.dev}/lib/modules/${kernel.modDirVersion}/build M=$PWD modules
  '';

  installPhase = ''
    install -D acer_kbd_rgb.ko       $out/lib/modules/${kernel.modDirVersion}/kernel/drivers/platform/x86/acer_kbd_rgb.ko
  '';

  meta = {
    description = "Acer CLV0001 RGB keyboard kernel module";
    license = lib.licenses.gpl2Only;
    platforms = lib.platforms.linux;
  };
}

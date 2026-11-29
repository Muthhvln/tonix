
{ lib, stdenv, kernel, kernelModuleMakeFlags }:

stdenv.mkDerivation {
  pname = "acer-kbd-rgb-kmod";
  version = "0.1.0";

  src = ../kernel;

  nativeBuildInputs = kernel.moduleBuildDependencies;

  makeFlags = kernelModuleMakeFlags ++ [
    "KERNELRELEASE=${kernel.modDirVersion}"
    "KDIR=${kernel.dev}/lib/modules/${kernel.modDirVersion}/build"
    "INSTALL_MOD_PATH=${placeholder "out"}"
  ];

  installTargets = [ "modules_install" ];

  installFlags = [
    "-C"
    "${kernel.dev}/lib/modules/${kernel.modDirVersion}/build"
    "M=$(PWD)"
  ];

  meta = {
    description = "Acer CLV0001 RGB keyboard kernel module";
    license = lib.licenses.gpl2Only;
    platforms = lib.platforms.linux;
  };
}


#!/bin/sh
# SPDX-License-Identifier: MPL-2.0
# Copyright (C) 2026 Jorge Conde
# La portada (firmware/site/index.html) lista para verla sin publicar: build/portada/ con sus imágenes y las fuentes de
# fm1-base, y {{VERSION}} / {{PKG}} con valores de muestra. Los enlaces a emu/, install/ y firmware/ no existen aquí.
#   herramientas/previa_portada.sh [VERSION]
set -e
cd "$(dirname "$0")/.."
V="${1:-dev}"
rm -rf build/portada
mkdir -p build/portada
cp -R firmware/site/img build/portada/img
cp -R fm1-base/web/fonts build/portada/fonts
sed -e "s/{{VERSION}}/$V/g" -e "s/{{PKG}}/nerdpocket-$V.fwsc/g" firmware/site/index.html > build/portada/index.html
echo "build/portada/index.html"

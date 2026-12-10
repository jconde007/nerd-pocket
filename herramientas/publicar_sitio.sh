#!/bin/sh
# SPDX-License-Identifier: MPL-2.0
# Copyright (C) 2026 Jorge Conde
# El sitio de Nerd Pocket (GitHub Pages) con nuestra portada. Hace lo mismo que fm1-base/tools/publish_site.sh (paquete,
# emulador, make_site.py y push a gh-pages), pero antes de subir cambia el index.html que sale de site/landing.md por
# firmware/site/index.html, con {{VERSION}} y {{PKG}} llenos. Se corre desde la carpeta COMPILAR de exportar_publico.sh.
#   herramientas/publicar_sitio.sh VERSION [PAQUETE]      (sin PAQUETE compila el release aquí)
#   SOLO_ARMAR=1 herramientas/publicar_sitio.sh VERSION   arma firmware/build/site sin subir nada
set -e
cd "$(dirname "$0")/.."
RAIZ="$(pwd)"
APP="$RAIZ/firmware"
V="${1:?uso: herramientas/publicar_sitio.sh VERSION [PAQUETE]}"
PY="${PYTHON:-python3}"
if [ -n "${2:-}" ]; then
    PKG="$(cd "$(dirname "$2")" && pwd)/$(basename "$2")"
    [ -f "$PKG" ] || { echo "publicar_sitio.sh: no existe $2"; exit 1; }
else
    "$PY" fm1-base/tools/build.py "$APP" --release "$V"
    PKG="$APP/build/nerdpocket-$V.fwsc"
fi
"$PY" fm1-base/tools/build.py "$APP" --web --release "$V"
"$PY" fm1-base/tools/make_site.py "$APP" "$PKG" "$V" "$APP/build/site"
SITIO="$APP/build/site"
PAQ="$(cd "$SITIO/firmware" && ls nerdpocket-*.fwsc | head -1)"
[ -n "$PAQ" ] || { echo "publicar_sitio.sh: make_site.py no dejó el paquete en firmware/"; exit 1; }
sed -e "s/{{VERSION}}/$V/g" -e "s/{{PKG}}/$PAQ/g" "$APP/site/index.html" > "$SITIO/index.html"
if grep -q "{{[A-Z_]*}}" "$SITIO/index.html"; then echo "publicar_sitio.sh: quedó un {{...}} sin llenar"; exit 1; fi
for img in $(grep -o 'src="img/[^"]*"' "$SITIO/index.html" | sed 's/src="//; s/"$//' | sort -u); do
    [ -f "$SITIO/$img" ] || { echo "publicar_sitio.sh: falta $img"; exit 1; }
done
[ -f "$SITIO/fonts/fonts.css" ] || { echo "publicar_sitio.sh: faltan las fuentes"; exit 1; }
[ -n "${SOLO_ARMAR:-}" ] && { echo "armado (sin subir): $SITIO"; exit 0; }
REMOTE="$(git remote get-url origin)"
SHA="$(git rev-parse --short HEAD)"
cd "$SITIO"
rm -rf .git
git init -q -b gh-pages
git add -A
git commit -q -m "Site for nerdpocket $V (from $SHA)"
git push -q -f "$REMOTE" gh-pages
rm -rf .git
REPO="$(printf %s "$REMOTE" | sed -E 's#(git@github.com:|https://github.com/)##; s#\.git$##')"
gh api -X POST "repos/$REPO/pages/builds" >/dev/null 2>&1 || echo "(no se pudo pedir el build de GitHub Pages: revisar Settings > Pages)"
echo "sitio de nerdpocket $V subido a gh-pages"

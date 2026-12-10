#!/bin/sh
set -eu
cd "$(dirname "$0")"
curl -fL --retry 3 'https://deb.schip.com.br/kits/schipia/0.21.1/schipia_0.21.1_amd64.deb' -o 'debs/schipia_0.21.1_amd64.deb.tmp'
echo "ee604e0d6a64522ed55ebb561ad0f705c1d66d24287f026b38c84f9b42844bb9  debs/schipia_0.21.1_amd64.deb.tmp" | sha256sum -c -
mv 'debs/schipia_0.21.1_amd64.deb.tmp' 'debs/schipia_0.21.1_amd64.deb'

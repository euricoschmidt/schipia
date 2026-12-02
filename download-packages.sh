#!/bin/sh
set -eu
cd "$(dirname "$0")"
curl -fL --retry 3 'https://deb.schip.com.br/kits/schipia/0.18.3/schipia_0.18.3_amd64.deb' -o 'debs/schipia_0.18.3_amd64.deb.tmp'
echo "64114afe47ff1a24dc8639a09049e41322d8b6bce987ec8c94092c3244a04656  debs/schipia_0.18.3_amd64.deb.tmp" | sha256sum -c -
mv 'debs/schipia_0.18.3_amd64.deb.tmp' 'debs/schipia_0.18.3_amd64.deb'

#!/bin/sh
set -eu
cd "$(dirname "$0")"
curl -fL --retry 3 'https://deb.schip.com.br/kits/schipia/0.18.1/schipia_0.18.1_amd64.deb' -o 'debs/schipia_0.18.1_amd64.deb.tmp'
echo "febb69493a4915a5ea05edfe190c0c33d456680768e6b3308c98308a9d04d15c  debs/schipia_0.18.1_amd64.deb.tmp" | sha256sum -c -
mv 'debs/schipia_0.18.1_amd64.deb.tmp' 'debs/schipia_0.18.1_amd64.deb'

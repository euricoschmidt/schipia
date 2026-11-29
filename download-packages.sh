#!/bin/sh
set -eu
cd "$(dirname "$0")"
curl -fL --retry 3 'https://deb.schip.com.br/kits/schipia/0.17.0/schipia_0.17.0_amd64.deb' -o 'debs/schipia_0.17.0_amd64.deb.tmp'
echo "559363714e6c701a8f2c66f7e1ee184469569513344bbeda3a6c96bc6a8b0e69  debs/schipia_0.17.0_amd64.deb.tmp" | sha256sum -c -
mv 'debs/schipia_0.17.0_amd64.deb.tmp' 'debs/schipia_0.17.0_amd64.deb'

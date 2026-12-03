#!/bin/sh
set -eu
cd "$(dirname "$0")"
curl -fL --retry 3 'https://deb.schip.com.br/kits/schipia/0.20.0/schipia_0.20.0_amd64.deb' -o 'debs/schipia_0.20.0_amd64.deb.tmp'
echo "8f3264e095791515eeaa2ca986dfa960f0dac175eb23b43c215c869ad6e5bc29  debs/schipia_0.20.0_amd64.deb.tmp" | sha256sum -c -
mv 'debs/schipia_0.20.0_amd64.deb.tmp' 'debs/schipia_0.20.0_amd64.deb'

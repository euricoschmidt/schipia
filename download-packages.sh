#!/bin/sh
set -eu
cd "$(dirname "$0")"
curl -fL --retry 3 'https://deb.schip.com.br/kits/schipia/0.19.0/schipia_0.19.0_amd64.deb' -o 'debs/schipia_0.19.0_amd64.deb.tmp'
echo "de43d866290d9f0064dc1a03966ac41daec0725a982be8b11e34c7c3956706d6  debs/schipia_0.19.0_amd64.deb.tmp" | sha256sum -c -
mv 'debs/schipia_0.19.0_amd64.deb.tmp' 'debs/schipia_0.19.0_amd64.deb'

#!/bin/sh
set -eu
cd "$(dirname "$0")"
curl -fL --retry 3 'https://deb.schip.com.br/kits/schipia/0.18.0/schipia_0.18.0_amd64.deb' -o 'debs/schipia_0.18.0_amd64.deb.tmp'
echo "dbfe57a137209d83b35deef6704d8de600f15361e24d4038d8a84082a7b40c52  debs/schipia_0.18.0_amd64.deb.tmp" | sha256sum -c -
mv 'debs/schipia_0.18.0_amd64.deb.tmp' 'debs/schipia_0.18.0_amd64.deb'

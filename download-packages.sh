#!/bin/sh
set -eu
cd "$(dirname "$0")"
curl -fL --retry 3 'https://deb.schip.com.br/kits/schipia/0.21.0/schipia_0.21.0_amd64.deb' -o 'debs/schipia_0.21.0_amd64.deb.tmp'
echo "b7a8c623d0a77d5f0ffc40252b041f748369dff947cdbc8f829176973f5c4c43  debs/schipia_0.21.0_amd64.deb.tmp" | sha256sum -c -
mv 'debs/schipia_0.21.0_amd64.deb.tmp' 'debs/schipia_0.21.0_amd64.deb'

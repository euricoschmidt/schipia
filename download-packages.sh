#!/bin/sh
set -eu
cd "$(dirname "$0")"
curl -fL --retry 3 'https://deb.schip.com.br/kits/schipia/0.16.0/schipia_0.16.0_amd64.deb' -o 'debs/schipia_0.16.0_amd64.deb.tmp'
echo "e3d8c958d38b3bb183a8d51ef1c76061a278ffbbde43769078a5acb34a103f31  debs/schipia_0.16.0_amd64.deb.tmp" | sha256sum -c -
mv 'debs/schipia_0.16.0_amd64.deb.tmp' 'debs/schipia_0.16.0_amd64.deb'

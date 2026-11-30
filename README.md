# schipia: distribuição binária

Versão **0.18.1**. Este repositório contém os pacotes, suas dependências Schip,
headers, documentação, exemplos em C e suíte de benchmarks. Nenhum checkout privado é necessário.

## Novidades da versão 0.18.1

- **Quantização `BF16`/`FP32` → `Q4`/`Q4P`/`Q4P-HQ` corrigida**: `schipia-qwen quantize-q4`, `quantize-q4p` e `quantize-q4p-hq` agora convertem corretamente modelos de origem `BF16` e `FP32` (preservando `embed`/`lm_head`/`router` em `Q8` para ativar os caminhos rápidos).
- **Paridade bit-a-bit no Continuous Batching (`Q4P`)**: `qw_batch_forward` agora usa exatamente a mesma atenção `sct_softmax` de 2 passes do `qw_forward` (`max_diff = 0.000e+00`, `8/8` idêntico no `qw_scheduler`).
- **AVX-512 VNNI opt-in (`SCHIPIA_AVX512_VNNI=1`)**: CPUs Xeon com AVX-512 passam a usar por padrão o caminho AVX2 `int8×int8` validado.
- **CLI, benchmark e documentação**: `usage:` completo no `schipia-qwen`, fallback sem `/usr/bin/time` em `benchmarks/run_suite.sh`, limite de 160 camadas atualizado em `MODELOS.md` e notas explícitas de metodologia em `DESEMPENHO.md`.
- **Destaques acumulados (0.15–0.18)**: Gramática JSON RFC 8259 (`qw_json_grammar_*`, `generate-json`), Scheduler Continuous Batching (`qw_scheduler`), Radix Prefix Cache (`libschiptree`), Multi-LoRA em runtime, KV Cache `Q4` (-72% RAM) e `Q8` (-48% RAM), até **160 camadas / 128K contexto**, GGUF zero-fricção (`qw_open`), `Q4P-HQ` e **GPU CUDA (FP32 + Tensor Cores `mma.sync`) / Vulkan 1.0** via `dlopen`.

Veja o histórico completo em [CHANGELOG.md](CHANGELOG.md), a referência técnica em [REFERENCE.md](REFERENCE.md), os benchmarks em [DESEMPENHO.md](DESEMPENHO.md), o guia de modelos em [MODELOS.md](MODELOS.md) e os 6 exemplos em C em [examples/README.md](examples/README.md).

## Instalação e atualização pelo APT (Debian 13 / amd64)

Configure o repositório uma vez. Como root, omita `sudo`:

```sh
sudo apt update
sudo apt install ca-certificates curl
curl -fsSLo /tmp/schip-apt-setup.sh https://deb.schip.com.br/setup.sh
sudo sh /tmp/schip-apt-setup.sh
```

Para instalar ou atualizar este projeto:

```sh
sudo apt update
sudo apt install schipia
```

O APT resolve as dependências. Pacotes `-dev` são opcionais e destinam-se à compilação.
Leia [Configuração do APT](APT.md) para conferir o sistema, configurar manualmente,
resolver erros e atualizar serviços que compartilham bancos.

## Instalação com os arquivos deste kit

```sh
sha256sum -c SHA256SUMS
./install.sh
```

O APT instala as dependências do sistema. Os pacotes são compilados para a
arquitetura indicada em `release.json`; as versões mínimas de libc e demais
bibliotecas constam nos campos `Depends` dos `.deb`. Confira antes de instalar:

```sh
for p in debs/*.deb; do dpkg-deb -f "$p" Package Version Architecture Depends; done
```

As bibliotecas ficam em `/usr/lib/schip`; os headers dos pacotes `-dev`, em
`/usr/include/schip`. As aplicações dependem desses pacotes compartilhados.
Serviços seguem os scripts de instalação dos respectivos pacotes.

## Desenvolver usando somente este repositório

Instale `build-essential`, `make`, `python3`, `pkg-config`, `libssl-dev` e
`zlib1g-dev`. Os exemplos de clientes SQL também usam `libmariadb-dev`.

```sh
make             # compila os exemplos com include/ e lib/ deste kit
make check       # executa os exemplos locais de verificação
make clean       # limpa somente os builds e dados de demonstração
```

Não é necessário instalar os pacotes para compilar os exemplos. Clientes HTTP,
SMTP e servidores de demonstração são compilados, mas não iniciados pelo teste
automático. `make check` do servidor SQL usa um banco temporário e porta própria.

Para desenvolver contra os pacotes instalados:

```sh
./install.sh --dev  # inclui headers e dependências de compilação
cc app.c -o app $(pkg-config --cflags --libs libschipbase)
# Para o motor de banco, use libschip no lugar de libschipbase.
```

## Conteúdo e atualização

- `debs/`: pacotes prontos e índices APT, com todas as dependências Schip deste kit.
- `include/` e `lib/`: SDK da mesma versão dos pacotes, para os exemplos locais.
- `examples/` ou `exemplos/`: código de aplicação demonstrativo; a implementação das bibliotecas não é distribuída.
- `release.json` e `SHA256SUMS`: versões e integridade dos arquivos entregues.
- `REFERENCE.md`, `manual/` e `docs/`, quando presentes: referência de API e operação.

Bibliotecas e aplicações com ABI incompatível devem ser atualizadas juntas.
Recompile seus programas quando mudar o ABI. Reinicie processos que usam uma
biblioteca atualizada; um processo aberto pode continuar usando a versão anterior.

Os `.deb` já estão prontos: `make` aqui compila os exemplos, não a implementação
das bibliotecas ou os pacotes. Respeite os termos do arquivo `LICENSE`.

Pacotes grandes são hospedados no repositório oficial. Após clonar pelo Git, execute `./download-packages.sh` antes de instalar ou verificar o kit. O download confere o SHA-256 antes de disponibilizar o pacote.

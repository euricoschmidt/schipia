# schipia: distribuição binária

Versão **0.18.3**. Este repositório contém os pacotes, suas dependências Schip,
headers, documentação, exemplos em C e suíte de benchmarks. Nenhum checkout privado é necessário.

## Novidades das versões 0.18.2 e 0.18.3

- **Prefill `BF16` ~10× mais rápido e `Q4P` +16% a +18% (`6×16` BLIS em L1)**: micro-kernels `6 tokens × 16 rows` AVX2 FMA sobre painel de 16 KiB em L1 (`Coder 1.5B BF16`: `11,7 → 114,1 tok/s`; `Qwen3-4B BF16`: `4,2 → 43,2 tok/s`; `Coder 1.5B Q4P`: `96,7 → 114,3 tok/s`; `Qwen3-4B Q4P`: `37,0 → 43,3 tok/s`).
- **Qualidade 4 bits aprimorada (`Q4P` e `Q4P-HQ`)**: busca MSE assimétrica com refinamento analítico de mínimos quadrados; `Q4P-HQ` agora protege também `v_proj` e `down_proj` críticos em `Q8` (`Qwen3-4B` PT-BR PPL `9,477 → 9,196`).
- **Tool Calling compatível com OpenAI (`schipia-qwen-server` + `qw_constraint_*`)**: `POST /v1/chat/completions` com `tools`, `tool_choice`, `parallel_tool_calls`, `response_format` (`json_object`/`json_schema`), streaming SSE com cancelamento imediato e `cached_tokens`, template de chat `Qwen3`/`Qwen2.5` byte-a-byte igual ao Transformers e serviço `schipia-qwen.service`.
- **Destaques acumulados (0.15–0.18.1)**: Gramática JSON RFC 8259, Scheduler Continuous Batching bit-a-bit idêntico (`qw_scheduler`), Radix Prefix Cache (`libschiptree`), Multi-LoRA em runtime, KV Cache `Q4`/`Q8`, até **160 camadas / 128K contexto**, GGUF zero-fricção (`qw_open`), `Q4P-HQ` e **GPU CUDA (FP32 + Tensor Cores `mma.sync`) / Vulkan 1.0** via `dlopen`.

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

# SeatOffset

Idiomas: [English](../README.md) | **Português** | [Русский](README.ru.md) | [Bahasa Indonesia](README.id.md)

Move a posição do motorista dentro de cada veículo, por modelo, sem editar o .dff. Ajuste dentro do jogo com um painel na tela (X / Y / Z e tamanho do passo). Só os veículos que você configurar entram no `.ini`.

## Requisitos

- GTA San Andreas Android **64 bits** (v2.10)
- AML (Android Mod Loader) / ZyZ ModLoader
- SAUtils (optional: adds the on/off item to the settings menu / opcional / опционально / opsional)

## Instalação

1. Baixe o `libSeatOffset64.so` na página **Releases** (ou no artifact do Actions).
2. Copie para a pasta `mods` do jogo (ex.: `Android_unprotected/data/com.rockstargames.gtasa/mods/`).
3. Abra o jogo. O arquivo de configuração é criado automaticamente na primeira execução.

## Configuração

`<AML config>/seatOffset/seatOffset.ini`

No jogo: entre num carro como motorista, toque em **SEAT** e use `-` / `+` em X, Y, Z. Mude o passo (1, 0.5, 0.2, 0.1, 0.05, 0.01) com `<` `>`. X: + direita / - esquerda, Y: + frente / - trás, Z: + cima / - baixo. Decimais aceitam ponto ou vírgula. Menu de configurações: **Seat Offset - Edit button** (ON/OFF). Formato da linha no ini: `ID=X Y Z # nome`, ex.: `596=0.1 0 0 # Police LS`.

### Estilo de sentar

A linha **Estilo** do painel troca o `AnimGroup` do carro (o mesmo valor da última coluna do `handling.cfg`), que define a pose e as animações do motorista (Banshee senta diferente do Enforcer). `Orig N` = estilo original do carro; `+`/`-` percorre 0-29 (grupos vazios são pulados) e volta a `Orig`. Salve e **saia e entre de novo no carro** para a pose nova valer.

No ini: 4º valor opcional, `ID=X Y Z S` (ex.: `541=0 0 0 5`). Para trocar a classe inteira use `GroupN=M`: todo carro que usa o estilo N passa a usar M (ex.: `Group0=5`). O estilo do modelo tem prioridade sobre `GroupN=M`.

Atenção: o estilo é gravado no handling, então carros que dividem a mesma linha do `handling.cfg` mudam juntos. Vale para os IDs 400-611.

## Compilação

Não precisa de PC. Suba o repositório no GitHub e rode o workflow **Build** (aba Actions). Para publicar uma versão, crie uma tag como `v1.0`: o `.so` é anexado à release automaticamente. Localmente: `ndk-build NDK_PROJECT_PATH=. APP_BUILD_SCRIPT=Android.mk NDK_APPLICATION_MK=Application.mk`.

## Créditos

Headers do AML (`mod/`): RusJJ. Interface do SAUtils (`include/isautils.h`): RusJJ. Arquivos de terceiros mantêm as próprias licenças.

## Licença

MIT: qualquer pessoa pode usar, modificar e redistribuir este código. Veja o [LICENSE](../LICENSE).

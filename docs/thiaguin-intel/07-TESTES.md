# Testes

## Resultado automático (Linux, GCC 13, Release, `-Werror`)

| Resultado | Casos |
|---|---|
| Aprovados | 3374 |
| Reprovados | 2 (`time_zone_fallback.cpp`) |
| Ignorados | 39 |

Os dois reprovados leem os dados de fuso horário do projeto. O servidor deles estava bloqueado no
ambiente de build, que usou os do Linux no lugar. Repita-os no Windows, com os dados corretos.

O código exclusivo do Windows (`xess_runtime.cpp`, `vk_xess_upscaler.cpp`, `ffx_runtime.cpp`,
`vulkan_instance.cpp`) passou só na checagem de compilação com MinGW e os headers da Intel. A interface Qt
não foi compilada, e nada foi executado em GPU Intel nem com o jogo.

# Testes manuais na Arc B580

Use uma cópia dos saves. Antes de cada medição, jogue a cena uma vez para aquecer o cache de shaders.

## Funcionamento

| # | Passo | Esperado no log |
|---|---|---|
| 1 | Abrir com XeSS e a DLL presente | `XeSS-SR runtime ... loaded` e `upscaler=XeSS` |
| 2 | Abrir sem a DLL | `XeSS-SR runtime not found` e `upscaler=FSR 3.1`; o jogo abre |
| 3 | Trocar a DLL por outro arquivo qualquer | `has no valid Intel signature`; o jogo abre |
| 4 | Redimensionar a janela e alternar tela cheia | Sem crash; volta para `upscaler=XeSS` |
| 5 | Resolução do emulador em 2x | `Ocarina temporal: off` (a imagem não alterna) |

## Desempenho

Mesma cena, mesmo save, 60 segundos, três repetições, com PresentMon. Compare:

| Variante | Upscaler | Entrada | Saída |
|---|---|---|---|
| A. `nx2` oficial | FSR | 1440p | 2160p |
| B. PR 1814 | XeSS | 1440p | 2160p |
| C. Esta branch | XeSS | 1440p | 2160p |
| C. Esta branch | FSR | 1440p | 2160p |

Registre média, 1% low, P95 e P99 de frametime, e tempo de CPU e GPU. B contra C mostra o efeito do item 1
da auditoria. A diferença só deve aparecer quando o limite for a CPU.

## Imagem

Procure ghosting em inimigos e vegetação, cintilação em texturas distantes, e borrões ao girar a câmera. O
item 7 deixa as texturas mais nítidas; se cintilarem mais que no PR original, anote a cena.

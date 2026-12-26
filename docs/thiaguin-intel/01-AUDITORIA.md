# THIAGUIN-INTEL: auditoria do XeSS (ciclos 0 e 1)

## Estado inicial

| Item | Valor |
|---|---|
| Base oficial | `nx2` em `e5770e3bf3` |
| XeSS experimental | PR 1814 em `de1791db06`, de Abdullah Al Nahian Abir |
| Distância | o PR estava 324 commits atrás do `nx2` |
| Conflitos | `ocarina_upscale.h`, `vk_ocarina_camera_motion.cpp`, `vk_rasterizer.cpp` |
| SDK Intel | XeSS SDK 3.0.2, commit `de0fb9c1c5` (o mesmo que o PR usa) |

Ficaram de fora do PR: o arquivo vazio `0`, criado por engano, e a mudança no workflow de CI.

## Problemas corrigidos

A coluna "Base" diz de onde vem a conclusão. Nenhum item foi medido em uma Arc B580.

| # | Problema | Efeito | Correção | Base |
|---|---|---|---|---|
| 1 | Com XeSS ativo, a thread de render esperava o worker em todo quadro (`WaitWorker`) | CPU serializada; o caminho FSR não faz isso | Espera só até a primeira saída do XeSS existir, ou após uma falha | Código |
| 2 | Se o driver recusasse extensões, features ou a versão Vulkan pedidas pelo XeSS, o jogo não abria | O XeSS virava obrigatório | Nova tentativa sem XeSS, para instância e dispositivo | Código |
| 3 | `xessVKInit` era chamado logo após pedir a compilação, e ele espera a compilação terminar | Travada na ativação | Consulta `xessGetPipelineBuildStatus` a cada quadro; o FSR desenha enquanto isso | `xess_vk.h` |
| 4 | Com um preset substituto, qualquer mudança de resolução do jogo recriava o contexto | Travadas com a resolução dinâmica do jogo | Recria só quando o preset escolhido volta a servir ou o substituto deixa de servir | Código |
| 5 | A escolha explícita de XeSS ou FSR ignorava a correção oficial #3963 | Imagem alternando quando a resolução não é 1x | A regra vale também para a escolha explícita | Código |
| 6 | O caminho dividido da câmera só aceitava cena com margem no DLSS | Escala de 87% incoerente entre os dois caminhos | Uma única regra para os dois | Código |
| 7 | O XeSS não aplicava *mip bias* às texturas | Texturas mais borradas | `log2(entrada / saída)` com resolução de saída fixa | Guia SR da Intel |
| 8 | A DLL era carregada sem verificar assinatura, com busca ampla de dependências | Uma DLL trocada na pasta seria executada | Exige assinatura da Intel; dependências só da pasta da DLL e do System32 | Código |
| 9 | Ultra Quality estava como 1,40x na tabela, e Ultra Quality Plus não existia | Preset substituto menos adequado | Tabela oficial (1,3 / 1,5 / 1,7 / 2,0 / 2,3 / 3,0) e novo modo | Guia SR da Intel |
| 10 | A sequência de jitter arredondava para baixo | Uma amostra a menos em 1080p para 1440p | Arredonda para cima só no XeSS | Guia SR da Intel |

## Verificado e correto

- Cor linear em [0, 1] com `LDR_INPUT_COLOR` e exposição 1,0. A saída não é elevada ao quadrado de novo.
- Motion vectors em pixels de entrada, do quadro atual para o anterior, sem jitter.
- Direção do jitter igual à convenção da Intel.
- Profundidade não invertida, layouts das imagens de entrada e saída, e chamadas do XeSS em uma única thread.

## Limitações conhecidas

- O XeSS roda depois do tonemapping do jogo. A Intel chama esse modo de experimental e não garante a qualidade.
- Objetos sem motion vectors próprios (exceto Link) usam só o movimento da câmera, com risco de ghosting.
- Uma falha de execução desliga o XeSS até o jogo reiniciar; o FSR assume.
- Nos modos de saída "Legacy" e "Match window" não há *mip bias*, porque os samplers sobrevivem ao redimensionamento da janela.
- XeSS Frame Generation exige Direct3D 12 no SDK 3.0.2. Não é viável neste renderizador Vulkan.
- A discussão do PR 1814 no GitHub não pôde ser lida. A auditoria usou o código e o histórico de commits.

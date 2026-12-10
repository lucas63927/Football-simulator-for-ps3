# Football Simulator 2027 - PS3

Esqueleto de homebrew para PS3 (PSL1GHT): menu inicial com D-pad/X.
A logica do simulador (HTML v41) ainda precisa ser portada para C.

## Gerar o .pkg pelo GitHub
1. Crie um repositorio no GitHub e envie todos estes arquivos (inclusive a pasta `.github`).
2. Abra a aba **Actions**, rode "Build PS3 PKG" (ou faca um commit).
3. A primeira execucao compila o toolchain (pode levar 30-60 min); as proximas usam cache.
4. Baixe o `.pkg` em **Artifacts**.

## Instalar
Somente em PS3 com firmware customizado (CFW/HEN): copie o .pkg para um pendrive
(ou use o Package Manager) e instale em *Package Manager > Install Package Files*.

## Build local
export PS3DEV=/usr/local/ps3dev && export PSL1GHT=$PS3DEV
export PATH=$PATH:$PS3DEV/bin:$PS3DEV/ppu/bin
make pkg

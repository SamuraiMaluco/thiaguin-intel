# Aplicar e compilar no Windows

Pré-requisitos: Git, CMake, Ninja, LLVM (clang-cl), Visual Studio 2022 Build Tools com o Windows SDK,
Vulkan SDK e Qt 6.8.3 (`win64_msvc2022_64` com `qtcharts`). O Qt que o projeto baixa não liga com o VS 2022.

## Aplicar

Dentro do clone, com `thiaguin-intel-ciclo1.patch` na pasta Downloads:

```powershell
git status
git fetch origin nx2
git switch -c thiaguin-ciclo1 e5770e3bf3
git apply --check "$HOME\Downloads\thiaguin-intel-ciclo1.patch"
git apply "$HOME\Downloads\thiaguin-intel-ciclo1.patch"
```

Se `git status` mostrar alterações suas, guarde-as antes com `git stash -u`. O patch não cria commits.

## Compilar

```powershell
. .\tools\windows\load-msvc-env.ps1
cmake -S . -B build-thiaguin -G Ninja -DCMAKE_BUILD_TYPE=Release -DCMAKE_C_COMPILER=clang-cl -DCMAKE_CXX_COMPILER=clang-cl -DLICHII_USE_BUNDLED_QT=OFF -DQt6_DIR=C:/Qt/6.8.3/msvc2022_64/lib/cmake/Qt6 -DLICHII_TESTS=ON -DBUILD_TESTING=ON
cmake --build build-thiaguin
.\build-thiaguin\bin\tests.exe "[xess],[ocarina]"
```

Executável: `build-thiaguin\bin\lichii.exe`.

## Runtime XeSS

Copie `bin\libxess.dll` do [XeSS SDK 3.0.2](https://github.com/intel/xess/releases/tag/v3.0.2) para a pasta
do executável. SHA-256 esperado:
`251659dd84a3e84de67c886a4186e01f3eca49b00641906fe38bb6b807e5d5b7`.

```powershell
Get-FileHash .\build-thiaguin\bin\libxess.dll
```

## Voltar ao original

```powershell
git stash -u
git switch nx2
```

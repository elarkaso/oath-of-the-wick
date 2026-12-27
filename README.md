# oath-of-the-wick

## První build a spuštění

Hra je zatím raný prototyp: postava strážce, pohyb, skok a míření myší. Příběh a souboje ještě implementované nejsou, záměr popisuje [docs/STORY.md](docs/STORY.md).

### Co je potřeba

- Git
- CMake 3.24 nebo novější (Ubuntu 22.04 má v repozitáři starší verzi, tam je potřeba novější z [cmake.org](https://cmake.org/download/))
- překladač C a C++ (C++ vyžaduje konfigurace knihovny raylib)
- připojení k internetu při první konfiguraci: CMake si sám stáhne raylib 6.0, ručně se neinstaluje

### Linux

Na Ubuntu a Debianu nejdřív nainstaluj závislosti:

```sh
sudo apt install git cmake build-essential libgl1-mesa-dev libx11-dev libxrandr-dev libxinerama-dev libxcursor-dev libxi-dev
```

Stáhni, přelož a spusť hru:

```sh
git clone https://github.com/elarkaso/oath-of-the-wick.git
cd oath-of-the-wick
cmake -S . -B build -DCMAKE_BUILD_TYPE=Release
cmake --build build --parallel
./build/oath_of_the_wick
```

Hra používá X11. Pod Waylandem běží přes XWayland, který většina desktopových distribucí obsahuje.

### Windows

Nainstaluj Git, CMake a Visual Studio (nebo Build Tools) s komponentou **Vývoj desktopových aplikací pomocí C++**. Potom v PowerShellu:

```powershell
git clone https://github.com/elarkaso/oath-of-the-wick.git
cd oath-of-the-wick
cmake -S . -B build
cmake --build build --config Release --parallel
.\build\Release\oath_of_the_wick.exe
```

### Ovládání

| Vstup | Akce |
| --- | --- |
| `A` / `D` | pohyb doleva / doprava |
| `Mezerník` | skok |
| Myš | míření |
| Levé tlačítko myši | přepnutí barvy zaměřovače |
| `Esc` | ukončení hry |

### Když build selže

- **`RandR headers not found` a podobné chyby:** chybí některý z vývojových balíčků X11 uvedených výše.
- **Stažení raylibu selhalo:** zkontroluj připojení a spusť konfiguraci znovu.
- **Build se chová divně po změně překladače nebo CMake:** smaž složku `build` a začni znovu od konfigurace.

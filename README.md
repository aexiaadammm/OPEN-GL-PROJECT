# Castel medieval – OpenGL

Proiect la disciplina **Prelucrare Grafică**, Universitatea Tehnică din Cluj-Napoca, anul 3 (2026).
Autoare: **Adam Ioana Alexia**, grupa 30231.

O scenă 3D cu un castel medieval și împrejurimile lui, realizată în **C++ și OpenGL 4.1**, pornind de la scheletul *Project Core* de la laborator.

![Vedere de ansamblu](imagini/ansamblu.jpg)

| | |
|---|---|
| ![Curtea](imagini/curte.jpg) | ![Noaptea](imagini/noapte.jpg) |
| ![Sala de banchet](imagini/sala.jpg) | ![Biblioteca](imagini/biblioteca.jpg) |

## Ce conține

- **Iluminare Blinn-Phong**: lumină ambientală, direcțională (soare / lună), lumini punctiforme cu atenuare (felinare, torțe, foc), un reflector de tip spot și materiale cu emisie
- **Umbre** cu shadow mapping (hartă de adâncime 4096², bias și PCF 3×3)
- **Ciclu zi / noapte**, cu skybox (cubemap) diferit ziua și noaptea
- **Ceață** exponențială la pătrat, estompată și pe cer spre orizont
- **Vânt** în vertex shader: steaguri care flutură și copaci care se leagănă
- **Foc** realizat cu un sistem de particule (instancing, billboarding, amestec aditiv)
- **Tur de prezentare** automat: poziția pe o curbă Catmull-Rom, orientarea cu cuaternioni (slerp)
- **Animații**: poarta (grilajul), cufărul cu capac (transformare ierarhică), tunul controlat din taste (translație, rotație, scalare)
- **Coliziuni** AABB, cu alunecare de-a lungul zidurilor
- **Moduri de vizualizare**: solid, wireframe, poligonal (flat shading), puncte

## Taste

| Tasta | Acțiune |
|---|---|
| W A S D, mouse | deplasare, privire |
| Space / Ctrl stânga | sus / jos |
| Shift stânga | alergare |
| T | tur de prezentare |
| E | deschide / închide poarta (lângă ea) |
| O | deschide / închide cufărul (lângă el) |
| N | zi / noapte |
| L | lumina de la fântână |
| U | umbre |
| F | ceață |
| V | vânt |
| C | coliziuni |
| 1 2 3 4 | solid / wireframe / poligonal / puncte |
| săgeți, PageUp/PageDown, Q/R, + / −, 0 | tunul: mutare, rotire, scalare, resetare |
| K | afișează poziția camerei în consolă |
| Esc | ieșire |

## Cum se compilează și rulează

1. Se deschide `PROIECT_PG.sln` în Visual Studio 2022.
2. Proiectul folosește bibliotecile de la laborator (*OpenGL_dev_libs*: GLFW, GLEW, GLM). În *Project Properties → VC++ Directories* se setează căile spre folderele lor `include` și `lib` (în fișierul proiectului sunt căile de pe calculatorul meu).
3. Se compilează în **Release x64**.
4. Executabilul trebuie rulat din folderul `PROIECT_PG/` (lângă `models/` și `shaders/`), pentru că modelele și shaderele sunt încărcate cu căi relative.

## Structura

- `PROIECT_PG/main.cpp` – inițializare, taste, cameră, animații, coliziuni, desenarea scenei
- `PROIECT_PG/SceneData.hpp` – pozițiile obiectelor, luminilor și cutiilor de coliziune
- `PROIECT_PG/shaders/` – shaderele (`basic`, `shadow`, `skybox`, `particle`)
- `PROIECT_PG/models/` – modelele `.obj` / `.mtl` și texturile folosite
- `PROIECT_PG/Documentatie_Castel.docx` – documentația proiectului

## Modele și texturi

- **[Poly Haven](https://polyhaven.com)** (CC0): fortul modular, butoaie, cufărul de comori, tunul, focul de tabără, găleata, capul de leu, copacii, mobilierul sălii și al bibliotecii, statuile, plantele și majoritatea texturilor
- **[Quaternius](https://quaternius.com)**, prin [Poly Pizza](https://poly.pizza) (CC0): hambarul, căruțele, cotețul, gardurile, snopii de fân, brazii și obiectele din curtea de antrenament
- **Obiectele din curte** (`models/obiecte_curte`): fișier primit de la o colegă, folosit cu permisiunea ei
- **Dragonul** de pe donjon: [Black Dragon, free3d.com](https://free3d.com/3d-model/black-dragon-rigged-and-game-ready-92023.html). Are licență *Personal Use*, așa că **nu este inclus în acest repository**. Programul funcționează și fără el; pentru a-l vedea, modelul se descarcă de pe site, se exportă ca `dragon.obj` (cu `dragon.mtl` și textura) și se pune în `PROIECT_PG/models/dragon/dragon/`.
- Restul construcțiilor (castelul, terenul, sala, podiumul etc.) sunt făcute în Blender.

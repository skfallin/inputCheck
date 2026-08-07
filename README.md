# InputCheck

[![Windows 10 x64](https://img.shields.io/badge/Windows-10%20x64-0078D6)](https://github.com/skfallin/inputCheck)
[![Portable](https://img.shields.io/badge/distribuzione-portatile-2ea44f)](https://github.com/skfallin/inputCheck)
[![License: MIT](https://img.shields.io/badge/licenza-MIT-yellow.svg)](LICENSE)
[![Build portable Windows executable](https://github.com/skfallin/inputCheck/actions/workflows/build-windows.yml/badge.svg)](https://github.com/skfallin/inputCheck/actions/workflows/build-windows.yml)

**InputCheck** è un tester portatile per tastiera e mouse destinato a portatili Windows 10 x64, soprattutto macchine datate o offline sulle quali installare runtime e pacchetti è scomodo o impossibile. Si copia il solo `InputCheck.exe`, si avvia con doppio clic, si mantiene la finestra in primo piano e si prova l'hardware.

## Perché esiste

Una diagnosi rapida deve distinguere un tasto bloccato, morto o che produce eventi fantasma da un problema di layout, driver o firmware. Su un vecchio portatile, però, installare software di test, un browser moderno o dipendenze aggiuntive può essere il problema principale. InputCheck offre una vista locale e immediata degli eventi che Windows riceve da tastiera e mouse, senza installatore, privilegi amministrativi, rete o file di configurazione.

Non è un keylogger, un software di rimappatura né un programma per test automatici: è uno strumento manuale per verificare l'input fisico che Windows espone alla finestra attiva.

## Funzioni

- Visualizzazione della tastiera ISO completa a 105 tasti, con frecce, tastierino numerico, `Enter` del numpad distinto e modificatori sinistro/destro (`Ctrl`, `Alt`, `Shift`, `Win`).
- Tasti multimediali e di sistema esposti da Windows, ad esempio volume, play/pausa, browser, posta e sospensione.
- Stato di pressione e rilascio; un tasto o pulsante attivo viene evidenziato nella vista.
- Per i controlli senza casella nel layout, log simbolico di virtual key e scan code, senza trasformarli in testo digitato.
- Mouse con pulsanti sinistro, destro, centrale, `X1` e `X2`; movimento relativo, posizione assoluta quando il dispositivo la segnala, rotella verticale e orizzontale.
- Log di eventi in memoria, limitato a 200 righe, e azione **PULISCI LOG**.

## Uso rapido sul portatile da verificare

1. Ottieni `InputCheck.exe` dall'artefatto della build GitHub Actions oppure generane uno sul computer di sviluppo.
2. Copia **solo** `InputCheck.exe` sul portatile da verificare e aprilo con doppio clic.
3. Mantieni la finestra in primo piano. L'acquisizione è intenzionalmente limitata alla finestra attiva.
4. Premi e rilascia ogni tasto, poi prova pulsanti, rotelle e movimenti del mouse. Verde indica una pressione; ambra evidenzia dati recenti di movimento o rotella.
5. Controlla il log per gli eventi senza controllo grafico corrispondente e puliscilo con **PULISCI LOG** o `Ctrl+L`.

`Esc` viene ignorato per non chiudere accidentalmente il test; usa `Alt+F4` per chiudere la finestra. Alla perdita del focus, InputCheck cancella gli stati di pressione e non processa input in background.

## Leggerezza e portabilità

L'applicazione è scritta in C++20 Unicode nativo per Win32. Riceve l'input con Raw Input e disegna con User32/GDI in double buffering. Non usa framework, motore web, thread in background o librerie applicative esterne.

L'artefatto MinGW-w64 locale osservato in questa preparazione è circa **228 KB**; la dimensione non è una garanzia e può variare con compilatore, linker e opzioni di build. Il percorso canonico di distribuzione è invece MSVC Release con CRT statico `/MT`.

“Portatile” non significa che l'eseguibile non usa DLL: usa le DLL di sistema e API-set fornite da Windows. Significa che sul computer da testare non occorrono un VC++ Redistributable separato, .NET, WebView2, Tauri o altri runtime applicativi installati.

## Privacy e sicurezza

- Il log conserva nomi simbolici dei controlli e codici `VK`/scan per quelli sconosciuti, non il contenuto dei caratteri digitati.
- Il gate di primo piano impedisce l'elaborazione degli input quando la finestra non è attiva; la perdita del focus azzera gli stati mostrati.
- Non usa hook globali, persistenza, rete, telemetria, elevazione o file di configurazione.
- Il log resta in memoria ed è limitato a 200 righe; viene perso alla chiusura.

## Requisiti e compatibilità

- Windows 10 x64. Non vengono dichiarati supporto o distribuzioni per altre architetture o sistemi operativi.
- Interfaccia pensata per DPI dal 100% al 200%. `GetDpiForWindow` viene risolto dinamicamente e usa un fallback basato sul device context per le prime versioni di Windows 10.
- L'eseguibile non è firmato. SmartScreen può mostrare un avviso: verifica provenienza e checksum prima di eseguirlo.

### Limiti hardware reali

Fn e alcuni tasti OEM gestiti esclusivamente da firmware possono non generare eventi per Windows e quindi non sono rilevabili in modo affidabile. Anche per i controlli esposti, comportamento di dispositivo, BIOS/firmware e driver può cambiare il risultato. Una prova fisica sul portatile Windows interessato resta necessaria.

## Download e distribuzione

I binari generati sono esclusi intenzionalmente da Git: un clone non contiene `dist/InputCheck.exe`. Dopo un push o una pull request, GitHub Actions esegue il workflow [Build portable Windows executable](https://github.com/skfallin/inputCheck/actions/workflows/build-windows.yml), genera una build MSVC Release x64 e allega `InputCheck.exe` insieme a `InputCheck.exe.sha256`.

Per scaricarli, apri la scheda **Actions** del repository, scegli una run completata del workflow, scorri fino ad **Artifacts** e scarica `InputCheck-windows-x64`. Non viene dichiarata né pubblicata alcuna GitHub Release. Gli sviluppatori possono generare localmente il proprio `dist/InputCheck.exe` con le procedure seguenti.

## Compilazione (solo computer di sviluppo)

Gli strumenti di compilazione servono soltanto sulla macchina dello sviluppatore, non sul portatile da testare. Servono Windows 10/11, Visual Studio o Visual Studio Build Tools con il workload C++ desktop e Windows SDK.

### Percorso MSVC canonico

Da un **x64 Native Tools Command Prompt for Visual Studio**:

```bat
build-msvc.bat
```

Lo script usa `cl` e `rc`, compila con `/MT` e scrive `dist\InputCheck.exe`.

In alternativa, CMake richiede MSVC e una configurazione x64:

```bat
cmake -S . -B build -A x64
cmake --build build --config Release
```

`CMakeLists.txt` imposta `MultiThreaded` (`/MT`) per Release; il risultato è `dist\InputCheck.exe` nella radice del progetto.

### Riproduzione MinGW-w64 esistente

Questo percorso riproduce il tipo di artefatto locale con un cross-toolchain MinGW-w64 x64 già installato, includendo il manifest come risorsa. Non è il percorso canonico CI.

```sh
mkdir -p build-mingw dist
x86_64-w64-mingw32-windres -I src src/resources.rc -O coff -o build-mingw/InputCheck.res
x86_64-w64-mingw32-g++ -std=c++20 -DUNICODE -D_UNICODE -DWIN32_LEAN_AND_MEAN -DNOMINMAX -DWINVER=0x0A00 -D_WIN32_WINNT=0x0A00 -Wall -Wextra -Wpedantic -Wconversion -Wshadow -Werror -municode -mwindows -static -static-libgcc -static-libstdc++ src/main.cpp build-mingw/InputCheck.res -o dist/InputCheck.exe -luser32 -lgdi32
```

## Verificare il checksum

Nell'artefatto CI, confronta il digest ottenuto con il contenuto di `InputCheck.exe.sha256` scaricato insieme all'eseguibile.

PowerShell:

```powershell
Get-FileHash .\InputCheck.exe -Algorithm SHA256
```

Unix/macOS, se il file è stato copiato localmente:

```sh
shasum -a 256 InputCheck.exe
```

## Architettura e struttura del repository

| Percorso | Ruolo |
| --- | --- |
| `src/main.cpp` | Finestra Win32, Raw Input, normalizzazione tasti, stato e rendering GDI. |
| `src/resources.rc`, `src/resource.h`, `src/app.manifest` | Risorse e manifest dell'applicazione. |
| `CMakeLists.txt` | Build CMake vincolata a Windows, MSVC e x64 con CRT statico. |
| `build-msvc.bat` | Build MSVC diretta e riproducibile. |
| `.github/workflows/build-windows.yml` | CI Windows: build Release, SHA-256 e artefatto scaricabile. |
| `README.md` | Uso, limiti, distribuzione e procedure di sviluppo. |

## CI, contributi e test

La CI viene eseguita su push e pull request: configura CMake x64 su Windows, compila Release, crea il SHA-256 e fallisce se manca l'eseguibile prima del caricamento dell'artefatto.

Per contribuire, mantieni l'app nativa e portatile, prova una build MSVC Release e verifica manualmente tastiera/mouse su un PC Windows 10 x64 reale quando la modifica riguarda l'input o il rendering. Lo stato di validazione corrente è: **controlli rigorosi di cross-compilazione, importazioni, risorse e checksum superati; in questo ambiente non è stato eseguito alcun test runtime dell'hardware Windows.**

## Licenza

InputCheck è distribuito secondo la licenza contenuta in [`LICENSE`](LICENSE).

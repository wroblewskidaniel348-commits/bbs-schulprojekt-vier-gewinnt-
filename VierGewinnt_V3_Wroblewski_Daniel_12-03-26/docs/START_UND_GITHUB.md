# Windows, VS Code und GitHub – Start ohne PowerShell

## 1. Sofortstart

ZIP vollstaendig entpacken. Im Explorer `START.bat` doppelklicken.
Das Skript ruft `BUILD.bat` auf, kompiliert die fuenf CPP-Dateien und startet erst bei erfolgreichem Build die neue `VierGewinnt.exe`. Bei einem Fehler bleibt das Fenster offen. Die EXE wird nicht mitgeliefert und nicht in Git eingecheckt.

## 2. VS Code

- Datei > Ordner oeffnen: genau den Ordner mit README.md, .vscode, src und include auswaehlen.
- C/C++ (Microsoft) unter Erweiterungen installieren.
- Alte Debug-Sitzung beenden (Umschalt + F5), alle alten Spielfenster schliessen.
- Ausfuehren und Debuggen (Strg + Umschalt + D) > Vier Gewinnt - gesamtes Projekt (F5) > F5.
- Alternativ ohne Debugger: Strg + Umschalt + P > Tasks: Run Task > Spiel starten.
- Strg + Umschalt + B baut nur das Spiel.

Nicht den Code-Runner oder die automatisch erstellte Aufgabe zum Kompilieren der aktiven Datei verwenden. Die neue Aufgabe heisst `Spiel kompilieren`, nicht `build`.

## 3. Compiler und Debugger

GCC muss installiert sein. BUILD.bat findet g++ im PATH oder unter typischen MSYS2-Pfaden auf C: und D:. Der Windows-Build bindet GCC-Laufzeitbibliotheken statisch ein, um fehlende MinGW-DLLs beim Start zu vermeiden.

Wenn GCC fehlt, installiere MSYS2 und GCC nach https://code.visualstudio.com/docs/cpp/config-mingw. Falls nur GDB fehlt, kann START.bat das Spiel trotzdem starten. Fuer F5 muss auch GDB installiert und im Windows-PATH auffindbar sein.

PATH ohne PowerShell aendern: Windows-Suche > Umgebungsvariablen fuer dieses Konto bearbeiten > Path > Bearbeiten > Neu > tatsaechlichen Compiler-bin-Ordner eintragen (z.B. C:\msys64\ucrt64\bin). VS Code danach vollstaendig schliessen und erneut oeffnen. Keine existierenden PATH-Eintraege loeschen. GCC und GDB sollten aus derselben Installation stammen.

## 4. Bestehendes GitHub-Repository aktualisieren

1. Vor dem Austausch einen Backup-Ordner ausserhalb des Repositorys erstellen oder den alten Stand committen. Spielstand und Highscore ggf. separat sichern.
2. In GitHub Desktop das bestehende Repository oeffnen (Repository > Show in Explorer). Alternativ in VS Code den geklonten Repository-Ordner oeffnen.
3. Alte verschachtelte Projektordner und alte .vscode-Konfiguration nach dem Backup aus dem Repository-Stamm entfernen, damit nur eine Version vorhanden ist. Den versteckten Ordner `.git` unbedingt behalten. Keine fremden Dateien blind entfernen.
4. Den Inhalt dieses ZIP direkt in den Repository-Stamm kopieren. README.md, .vscode, .github, src und include muessen auf derselben Ebene liegen. `.gitignore` mitnehmen. Nicht die ZIP oder einen zusaetzlichen Ordner in das Repository kopieren.
5. Den Repository-Stamm in VS Code neu oeffnen, START.bat oder F5 testen.
6. In GitHub Desktop die Aenderungen pruefen, Commit erstellen und Push origin anklicken. Alternativ VS Code Quellcodeverwaltung > Commit > Aenderungen synchronisieren.
7. Auf GitHub unter Actions den Build kontrollieren. GitHub fuehrt VS-Code-JSON nicht aus.

## 5. Typische Fehler

| Meldung | Loesung |
| --- | --- |
| preLaunchTask 'build' exit code 1 | Alte oder falsche VS-Code-Konfiguration. Richtigen Ordner oeffnen und neue Debug-Konfiguration auswaehlen. |
| launch: program does not exist | Build zuerst erfolgreich ausfuehren. Auf Windows muss VierGewinnt.exe im Projektstamm entstehen. |
| g++ wurde nicht gefunden | Compiler installieren bzw. PATH pruefen. |
| miDebuggerPath invalid | GDB installieren oder PATH korrigieren; START.bat braucht keinen GDB. |
| cannot open output file / Permission denied | Altes Spielfenster und Debug-Sitzung schliessen. |

Windows und VS Code muessen auf Daniels PC noch praktisch getestet werden. Linux-Tests und statische Konfigurationspruefung sind dokumentiert.

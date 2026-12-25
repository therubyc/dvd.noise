# dvd.noise

Ein Klanglabor für Dub, Ambient und Deep House. Gesucht ist ein Hintergrund, der eine Aufnahme zusammenhält und zwischen Bass, Akkord und Echo weiterlebt. Die zentrale Hörfrage lautet **Was fehlt, wenn man die Fläche stummschaltet?**

## 0.3.0 · Surface

[Windows x64](https://github.com/therubyc/dvd.noise/actions/runs/51776983546/artifacts/17845381246) · [macOS Universal (Apple Silicon und Intel)](https://github.com/therubyc/dvd.noise/actions/runs/51777146934/artifacts/17846400418) · [Bedienung, Nutzungsrechte und Paper](plugin/SURFACE.md)

Bei GitHub anmelden und beide ZIP-Ebenen entpacken. Das komplette Bundle `dvd.noise.vst3` in den VST3-Ordner kopieren. Die Downloads sind zeitlich begrenzt. Der Mac-Build ist lokal signiert und nicht notarisiert.

**17 Runout dub** kombiniert einen wiederkehrenden Schleifer mit der Vinyl-Verzerrung. Unter **Vinyl + Textures** kannst du beide getrennt regeln. Für den direkten Vergleich wähle **15 Outer edge** und bewege nur **Inner** von außen nach innen. **16 Last groove** bringt zusätzlich mehr Drive und einen anderen Nadelradius ins Spiel.

Die Szenen 17–20 zeigen Runout, Capstan, Porcelain Rain und Vent Shaft. Die vier synthetischen Texturen darfst du auch kommerziell ohne Namensnennung verwenden. Bei älteren Projekten starten beide neuen Effekte ausgeschaltet.

## 0.2.0 · Field Lab

VST3-Audioeffekt für Mono- und Stereospuren. Sechs Klangquellen, drei zusätzliche Lab-Modi und 14 Szenen.

[Windows x64](https://github.com/therubyc/dvd.noise/actions/runs/51654089308/artifacts/17795518319) · [macOS Universal (Apple Silicon und Intel)](https://github.com/therubyc/dvd.noise/actions/runs/51655620542/artifacts/17797875180) · [Bedienung](plugin/FIELD-LAB.md) · [Quellcode](plugin/)

Die Downloads sind zeitlich begrenzte GitHub-Actions-Artefakte. Bei GitHub anmelden und beide ZIP-Ebenen entpacken. Das komplette Bundle `dvd.noise.vst3` in den VST3-Ordner kopieren. Der Mac-Build ist lokal signiert und nicht notarisiert.

**[Field Lab anhören · 28 Sekunden](demos/dvd.noise-02-Field-Lab.mp3)**

| Zeit | Szene | Modus |
| --- | --- | --- |
| 0:00 | Trockener Puls und Akkord | Eingang |
| 0:04 | 09 Transformer | Coil · frei laufend |
| 0:08 | 10 Bus chatter | Coil · Follow |
| 0:12 | 11 Phase detector | Lock-In · Follow |
| 0:16 | 12 Ghost relay | Lock-In · Duck |
| 0:20 | 13 Live wires | Patch · Follow |
| 0:24 | 14 Feedback desk | Patch · frei laufend |

Zum Einstieg Szene 11 hinter einen kurzen D-Moll-Akkord legen. Tune langsam um 17 % bewegen und mit Regen die Frequenzauswahl verengen. Für den Lab-Layer allein Dry, Origin, Dust und Residue auf null stellen. Free und Duck können auch bei gestopptem Transport hörbar bleiben.

Die folgenden vier Studien dokumentieren die Entwicklung vor der Echtzeitversion.

## Hörpfad

1. [Dub Study](demos/dvd.noise-00-Dub-Study.mp3) ist der bisherige Favorit. Den Puls und den ursprünglichen Charakter erhalten.
2. [Air A/B](demos/dvd.noise-AB.mp3) zeigt die Grenze von gefiltertem Rauschen. Alle acht Sekunden wechselt die Zusatzspur zwischen aus und an.
3. [Undercurrent](demos/dvd.noise-Undercurrent.mp3) ersetzt den gleichmäßigen Luftstrom durch kurze, wiederkehrende Fragmente.
4. [Afterglow](demos/dvd.noise-Afterglow.mp3) lässt die Fläche aus den jeweiligen Akkorden und Echos entstehen.

[Studiojournal, Quellen und Plugin-Entwurf](STUDIO.md) · [Renderer](lab/) · [Alle MP3s](demos/)

## 01 · Dub Study

32 Sekunden bei 90 BPM, D-Moll. Die erste Runde kam sehr gut an. Das spätere Feedback zu White Noise bezieht sich auf Air. Die sechs Stimmen bleiben als eigenständige Klangfarben erhalten.

| Solo | Verfahren |
| --- | --- |
| [Pressure](demos/dvd.noise-01-Pressure.mp3) | Bewegte Tiefpässe und breite Resonanzen um 110 und 293 Hz geben dem Luftstrom Gewicht. |
| [Phantom Chords](demos/dvd.noise-02-Phantom-Chords.mp3) | Gestimmte Resonatoren lassen einen Dm9 aus dem Rauschen auftauchen. |
| [Magnetic Memory](demos/dvd.noise-03-Magnetic-Memory.mp3) | Schwankende Obertöne, kurze Pegelverluste und weiche Sättigung erzeugen den Eindruck eines alten Bandes. |
| [Organic Dust](demos/dvd.noise-04-Organic-Dust.mp3) | Einzelne Impulse werden durch zwei unterschiedlich lange Echos zu einer rhythmischen Schicht. |
| [Transmission](demos/dvd.noise-05-Transmission.mp3) | Unterbrochene Resonanzbänder wirken wie Fragmente einer Funkübertragung. |
| [Submerged](demos/dvd.noise-06-Submerged.mp3) | Impulse regen langsam ausklingende, leicht unharmonische Resonanzen an. |

## 02 · Air

[Mit Zusatzspur](demos/dvd.noise-With-Air.mp3) · [Zusatzspur solo, 2,7-fach angehoben](demos/dvd.noise-Air-Solo.mp3)

Undertow, Murmur und Oxide teilen sich eine breitbandige Quelle. Trotz Filterbewegung und Feedback blieb der Höreindruck zu nah an weißem Rauschen. Diesen Versuch als Gegenprobe behalten. Für das A/B gilt derselbe Grundpegel. Die ursprüngliche Dub Study enthält bereits Texturen.

## 03 · Undercurrent

[ABC-Vergleich](demos/dvd.noise-ABC.mp3) mit Flutter ab 0:00, Current ab 0:08 und Residual ab 0:16. Flutter trägt die auffälligen Gesten, Current den tieferen Verlauf und Residual die Tonalität. Alle drei Varianten sind Mischungen. Die erste Fassung klang zu sehr nach einzelnen Rufen. Die finale Fassung begrenzt diese Spitzen. Die Wirkung bleibt etwas unter Wasser. Eine trockenere Variante steht noch aus.

## 04 · Afterglow

| Zeit | Inhalt |
| --- | --- |
| 0:00 / 0:08 | Soft Dub erst solo, dann im Groove. Versetzte Akkorde, 375 ms Echo, Current im Hintergrund. |
| 0:24 / 0:32 | Glass Tide erst solo, dann im Groove. Einzelne Töne, 562,5 ms Echo, Residual im Hintergrund. |

Je 16 Takte bei 120 BPM. Die vollständigen WAVs dauern jeweils 32 Sekunden. Die Klicks im ersten Entwurf verdeckten die Harmonie. Im finalen Versuch sind sie deutlich leiser. Beide Studien sind noch offen für Feedback.

## Lokal rendern

Im Repo-Stamm mit Node.js, Python 3 und FFmpeg im PATH ausführen. Die ersten beiden Runden brauchen keine Python-Pakete.

~~~sh
python lab/render.py
~~~

Die Ausgaben landen in build/. Gleichnamige Renderdateien werden ersetzt. Die zehn MP3s der ersten zwei Runden wurden unter Windows neu erzeugt und bytegenau mit den archivierten Beispielen verglichen. Andere Encoder-Versionen können abweichen.

Für die folgenden zwei Runden in einer Python-Umgebung mit NumPy und SciPy der Reihe nach ausführen.

~~~sh
python -m pip install numpy scipy
python lab/undercurrent.py
python lab/afterglow.py
~~~

Diese beiden Skripte wurden aus den Sitzungsprotokollen rekonstruiert und syntaktisch geprüft. Der erneute Audiotest steht aus. Die MP3s in demos/ sind die ursprünglichen Hörfassungen. Die Python-Skripte erzeugen die vollständigen Stereo-WAVs mit 48 kHz aus intern mit 24 kHz berechneten Signalen. Die Normalisierung über ganze Dateien und die zirkulären Delays sind Offline-Verfahren.

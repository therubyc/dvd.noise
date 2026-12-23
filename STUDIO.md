# Studiojournal

## Was wir aus den Referenzen mitnehmen

- [Rhythm & Sound – Carrier](https://music.apple.com/us/album/carrier-single/563824677) war der Ausgangspunkt für die zusätzliche Atmosphäre. In kurzen Ausschnitten fällt eine vokalartige, rhythmisch wiederkehrende Bewegung auf. Die gesuchte Schicht füllt die Zwischenräume, auch wenn dieses auffällige Detail verschwindet. Wie das Original produziert wurde, bleibt offen.
- [Naomi, Monument Festival 2026, Haven Stage](https://soundcloud.com/naominice/monumentfestival2026naomi) erweitert die Richtung zu Deep House. Bei 41:08 nennt Naomi selbst Grant & Finnoh – Sensational (Brawther Dub). Bei 1:37:08 nennt ein Hörer Steve Rachmad – Himalaya Magic. Die zweite ID ist unbestätigt. Für Afterglow standen nur Kommentare und Trackhinweise zur Verfügung. Ein Hörvergleich mit dem Set steht aus.
- Weitere Hörziele sind die Mikrorhythmen von Pole und Jan Jelinek, die räumliche Tiefe von Porter Ricks und die weichen Akkordflächen von cv313 und Yagya. Alle Demos sind eigene Synthesen. Es wurden keine Ausschnitte der Referenztracks eingebaut.

## Ausgangsmaterial und Werkzeuge

[Hainbach × AudioThing Noises](https://www.audiothing.net/instruments/noises/) verbindet Aufnahmen aus Messgeräten, Magnetfeldern und Alltag mit spielbarer Bewegung. Es ist kostenpflichtig. Der wichtigste Impuls für dvd.noise ist, Quellen mit einer eigenen zeitlichen Struktur zu verwenden.

| Ansatz | Werkzeuge zum Vergleichen |
| --- | --- |
| Eigene Geräusche, Duck und Follow | [Tumult](https://github.com/consint/Tumult) und [Isolation Loops](https://www.youtube.com/watch?v=AIg8lebON0c) |
| Dunkler Luftdruck | [DarkNoise](https://www.airwindows.com/darknoise/) und VoiceOfTheStarship |
| Mechanik, Abrieb und Drift | [CHOW Tape](https://chowdsp.com/products.html), [TapeDust](https://www.airwindows.com/tapedust/), [Vinyl](https://izotope.com/products/vinyl) |
| Übertragung und Beschädigung | [Moon Echo](https://www.audiothing.net/effects/moon-echo/) und [Lofi Oddity](https://aberrantdsp.com/plugins/lofi-oddity/) |

Die Werkzeuge sind Anregungen. Die Renderer laufen unabhängig davon. Für eine eigene Samplebank zuerst Mischerrauschen, Lüfter, Raumton und den Model D durch einen resonierenden Filter aufnehmen. Nutzungsrechte vor jeder Weitergabe von Fremdsamples separat prüfen.

## Drei Versuche in Ableton

1. **Phantom Chords.** Rauschen auf fünf parallele Bandpässe bei 146,83 / 174,61 / 220 / 261,63 / 329,63 Hz verteilen. Einzelne Pegel unabhängig bewegen. Hall 7–12 Sekunden, Höhen ab 2,5 kHz absenken. Bei geschlossenem Harmony-Regler soll die Tonhöhe gerade verschwinden.
2. **Magnetic Memory.** Eine Minute aus Raumton und einem leisen Akkord aufnehmen. Sieben Halbtöne tiefer abspielen, durch Bandemulation schicken und erneut aufnehmen. Zwei Generationen mit abgeglichenem Pegel vergleichen. Fragmente in dvd.warp einfrieren.
3. **Gemeinsamer Raum.** Fläche, Akkord und einzelne Silben in denselben gefilterten Echo-Return schicken. Bei 90 BPM mit 500 ms, 42 % Feedback und maximal 1,5 dB Ducking durch die Kick starten. Für freie Schichten Looplängen von 17,3 / 31,7 / 43 / 67,4 Sekunden testen. Prüfen, ob eine ruhige Stimme verständlich bleibt.

## Entwurf für das Instrument

Ein frei laufender Generator ohne MIDI-Zwang mit optionalem Audioeingang. Die sechs Solo-Stimmen aus Dub Study als Ausgangspunkte sichern. Atmosphäre als getrennt mischbare Zusatzspur anbieten. Electrical als weitere Quelle für Netzbrummen und Einstreuungen testen.

| Regler | Hörbare Funktion |
| --- | --- |
| Mass | Verhältnis von tiefem Druck zu mittleren Resonanzen |
| Distance | Direktsignal, Höhendämpfung und frühe Reflexionen |
| Age | Drift, Sättigung und Aussetzer |
| Density | Häufigkeit und Überlappung kurzer Ereignisse |
| Drift | Langsame gekoppelte Abweichungen von Tonhöhe, Filtern und Delayzeit |
| Memory | Dauer und Färbung des Feedbacks |
| Harmony | Anteil gestimmter Resonanzen mit Pegelausgleich |
| Interaction | Eingangshüllkurve zwischen Duck, frei laufend und Follow |

Als nächste Studie denselben Akkord in vier Wegen testen. Chord Memory hält seine Resonanzen, Ghost Percussion übernimmt nur die Anschlagzeiten, Dub Cloud verwischt Wiederholungen und Room Tone bleibt in Pausen bestehen. Dafür braucht ein späteres Plugin einen echten Eingang. Afterglow arbeitet mit intern erzeugten Noten.

## Nächster Hörtest und technische Grenzen

- Originalen Groove einfrieren. Dieselben acht Takte trocken, mit Air und mit der neuen Fläche bei vergleichbarer Lautheit abhören. Die Solo-Lautstärke getrennt einstellen.
- Nach dem Ausschalten sollte Tiefe fehlen. Im Mix dürfen weder ein gleichmäßiger Luftstrom noch einzelne Vogelrufe oder Klicks die Aufmerksamkeit übernehmen. Mit Kopfhörer, leise und mono gegenprüfen.
- Offline-Normalisierung durch kalibrierte Verstärkung und geglättete Pegelmessung ersetzen. Für die Delaywege begrenzte Ringpuffer und stabile Rückkopplung vorsehen. Keine Speicherallokation im Audiothread. Stille, extreme Reglerstellungen, Sampleratenwechsel und Langzeitstabilität testen.
- Erst nach dem Klangtest die Oberfläche im Stil eines Messgeräts ausarbeiten. Später eigene Aufnahmen, reproduzierbare Zufallsstarts und einen 60-Sekunden-Mitschnitt mit WAV-Export ergänzen.

Arbeitstitel für Presets sind Abandoned Substation, Magnetic Ocean, Last Broadcast, Concrete Rain, Carrier Residue, Sleeping Machinery, Data Recovery, Room Without People und Instructions For Return.

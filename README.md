# Wechselseitiger Ausschluss (Mutual Exclusion)

Zwei Tasks erhöhen gleichzeitig dieselbe globale Variable `value`, jede
1.000.000-mal. Am Ende müsste `value` also 2.000.000 sein – das Programm gibt
aber einen anderen Wert aus.

## Aufgaben

1. Beschreiben Sie, warum das Beispiel nicht funktioniert.
2. Entwickeln Sie verschiedene Lösungen, die das richtige Ergebnis liefern.
   Messen Sie für jede Lösung die benötigte Zeit und vergleichen Sie die
   Lösungen miteinander.

## Bauen und Starten

Das Projekt ist für den ESP32-C3 mit ESP-IDF 6.1 eingerichtet.

```sh
idf.py build
idf.py -p COM<n> flash monitor   # Monitor mit Ctrl+] beenden
```

## Ausgabe

Nach dem Start gibt das Programm den Wert von `value` und die benötigte Zeit
aus:

```text
I (...) main: Value: <Wert> (expected 2000000, used <Zeit> ms)
```

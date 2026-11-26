# Wechselseitiger Ausschluss (Mutual Exclusion)

Zwei Tasks erhöhen gleichzeitig dieselbe globale Variable `value`, jeder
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

## Tipps

Versuchen Sie es zuerst ohne Tipps – sie sind zum Aufklappen.

<!-- markdownlint-disable MD033 -->
<details>
<summary>Tipp 1: Lösungsansätze</summary>

`value++` muss als kritische Region ablaufen: Während ein Task `value` liest,
erhöht und zurückschreibt, darf der andere Task nicht dazwischenkommen. Dafür
gibt es mehrere Wege:

- **Semaphor (Mutex):** Ein Task wartet, bis der andere die kritische Region
  verlassen hat.
- **Scheduler anhalten:** Während der kritischen Region wechselt der Scheduler
  nicht zum anderen Task.
- **Interrupts sperren:** Ohne Tick-Interrupt kann der Scheduler den laufenden
  Task nicht unterbrechen.
- **Atomare Operation:** Lesen, Erhöhen und Schreiben laufen als ein
  unteilbarer Schritt ab.
- **Lokal zählen:** Jeder Task zählt in einer lokalen Variable und addiert sein
  Ergebnis am Ende einmal – geschützt – zu `value`.

Vergleichen Sie auch, ob Sie jede einzelne Erhöhung schützen oder die ganze
Schleife.

</details>

<details>
<summary>Tipp 2: Passende Funktionen</summary>

- **Semaphor (Mutex)** (`#include <freertos/semphr.h>`): den Mutex mit
  `xSemaphoreCreateMutex()` in `app_main()` vor dem Start der Tasks erzeugen,
  dann `xSemaphoreTake(mutex, portMAX_DELAY)` und `xSemaphoreGive(mutex)`.
- **Scheduler anhalten:** `vTaskSuspendAll()` und `xTaskResumeAll()`.
- **Interrupts sperren:** `taskENTER_CRITICAL(&lock)` und
  `taskEXIT_CRITICAL(&lock)` mit
  `static portMUX_TYPE lock = portMUX_INITIALIZER_UNLOCKED;`.
- **Atomare Operation** (`#include <stdatomic.h>`): `value` als
  `static _Atomic uint32_t value = 0;` deklarieren und mit
  `atomic_fetch_add(&value, 1)` erhöhen. Der ESP32-C3 hat keine atomaren
  Maschinenbefehle – finden Sie heraus, wie `atomic_fetch_add` hier trotzdem
  funktioniert und was das für die gemessene Zeit bedeutet.

</details>
<!-- markdownlint-enable MD033 -->

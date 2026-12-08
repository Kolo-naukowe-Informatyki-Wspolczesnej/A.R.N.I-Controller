# Kontroler do robota A.R.N.I (ESP32)

Bezprzewodowy nadajnik oparty na **ESP32-C3 SuperMini**, komunikujący się z robotem **A.R.N.I** za pomocą protokołu **ESP-NOW**.

> [!TIP]
> **Pełna dokumentacja projektu (schematy, instrukcja uruchomienia, BOM):** [Otwórz A.R.N.I Wiki (GitHub Pages)](https://kolo-naukowe-informatyki-wspolczesnej.github.io/A.R.N.I-Wiki/)

## Potrzebne komponenty
- **ESP32-C3 SuperMini**
- Moduł gałki analogowej (joystick 2-osiowy z przyciskiem)
- Zasilanie: bateria **9 V** + przetwornica step-down **Mini360** (wyregulowana na **5,0 V**)
- Złączki **WAGO** do rozprowadzenia wspólnej masy `GND`

---

## Podłączenie zasilania
*Przed podłączeniem płytki ESP32 wyreguluj przetwornicę Mini360 multimetrem na **5,00 V – 5,05 V**.*

| Zasilanie (Mini360) | Pin ESP32 | Opis                                                                 |
|---------------------|-----------|----------------------------------------------------------------------|
| `OUT-`              | `GND`     | Wspólna masa układu                                                  |
| `OUT+`              | `5V`      | Zasilanie płytki ESP32 *(odłącz ten przewód przed podpięciem USB!)* |

---

## Podłączenie gałki analogowej (osie X/Y)

| Pin gałki | Pin ESP32 | Opis                                                                   |
|-----------|-----------|------------------------------------------------------------------------|
| `GND`     | `GND`     | Wspólna masa (np. wpięta do wspólnej złączki WAGO)                     |
| `+5V`     | `3.3V`    | Piny ADC w ESP32 pracują w logice 3,3 V — nie podawać napięcia wyższego niż 3,3 V |
| `VRX`     | `GPIO 0`  | Oś X (skręt — `steer`)                                                 |
| `VRY`     | `GPIO 1`  | Oś Y (gaz przód/tył — `throttle`)                                      |

---

## Podłączenie przycisku (wyzwolenie serwa i dźwięku)

| Pin gałki | Pin ESP32 | Opis                                          |
|-----------|-----------|-----------------------------------------------|
| Nóżka 1   | `GPIO 2`  | Przycisk (`SW` — wewnętrzny `INPUT_PULLUP`)   |
| Nóżka 2   | `GND`     | Wspólna masa                                  |

*(Uwaga: upewnij się, że wartość `PIN_SW` w pliku `config.h` odpowiada wybranemu pinowi — `GPIO 2` lub `GPIO 3`).*

---

## Schemat podłączenia
**WAŻNE:** Ten konkretny kontroler oparto o przetwornicę step-down **Mini360**, ale może to być dowolny step-down obniżający napięcie baterii do stabilnego **5,0 V**.

![Schemat podłączeń](docs/schemat_kontroler.drawio.png)

---

## Algorytm działania

### Pętla główna kontrolera
```mermaid
flowchart TD
    Start([Start programu]) --> InitSerial["Serial.begin(115200)"]
    InitSerial --> JoyBegin["joystick.begin()<br/>- PIN_SW jako INPUT_PULLUP<br/>- rozdzielczość ADC = 12 bitów"]
    JoyBegin --> RadioBegin["radio.begin()<br/>- tryb WiFi STA, moc 8.5 dBm"]
    
    RadioBegin --> EspInit{"esp_now_init() == OK?"}
    EspInit -- Nie --> ErrInit["Serial: 'ESP-NOW init error'<br/>zwróć false"] --> LoopStart
    EspInit -- Tak --> RegCb["Rejestracja callbacku onDataSent()<br/>Konfiguracja i dodanie odbiorcy (Peer)"]
    
    RegCb --> PeerOk{"esp_now_add_peer() == OK?"}
    PeerOk -- Nie --> ErrPeer["Serial: 'Failed to add receiver'<br/>zwróć false"] --> LoopStart
    PeerOk -- Tak --> Ready["Serial: 'ESP-NOW transmitter ready!'<br/>zwróć true"] --> LoopStart

    subgraph Pętla główna [loop]
        LoopStart([Początek loop]) --> ReadJoy["joystick.read()<br/>- odczyt rawX, rawY (ADC)<br/>- przeliczenie osi przez processAxis()<br/>- odczyt przycisku (!digitalRead)"]
        ReadJoy --> SendRadio["radio.send(data)<br/>wysłanie struktury ControlerData przez ESP-NOW"]
        SendRadio --> PrintSerial["Serial.printf(...)<br/>wypisanie danych na monitor portu"]
        PrintSerial --> Delay["delay(20 ms)"]
        Delay --> LoopStart
    end

    SendRadio -. "Asynchronicznie po wysłaniu" .-> Callback(["Callback: Radio::onDataSent()"])
    Callback --> CheckStatus{"status == ESP_NOW_SEND_SUCCESS?"}
    CheckStatus -- Tak --> PrintOK["Serial.println('OK')"]
    CheckStatus -- Nie --> PrintErr["Serial.println('ERROR')"]
```

### Przetwarzanie osi analogowej (`processAxis`)
```mermaid
flowchart TD
    Start([Start: processAxis rawVal, center]) --> CheckDeadzone{"|rawVal - center| <= DEADZONE (80)?"}
    CheckDeadzone -- Tak --> RetZero(["Zwróć 0"])
    CheckDeadzone -- Nie --> CheckSide{"rawVal < center?"}
    
    CheckSide -- Tak --> MapNeg["Przeskaluj zakres:<br/>(0 .. center - DEADZONE) -> (-100 .. 0)<br/>Ogranicz przez constrain(-100, 0)"]
    MapNeg --> RetNeg(["Zwróć wynik ujemny"])
    
    CheckSide -- Nie --> MapPos["Przeskaluj zakres:<br/>(center + DEADZONE .. 4095) -> (0 .. 100)<br/>Ogranicz przez constrain(0, 100)"]
    MapPos --> RetPos(["Zwróć wynik dodatni"])
```

# Kontroler do robota oparty na esp32

## Potrzebne jest:
- ESP32 (najlepiej c3 super mini bo na nim robimy)
- Gałka analogowa
- Źródło zasilania podającę do 5V (np. bateria 9v ze step down)

## Podłączenie zasilania 
| Zasilanie | ESP PIN | Tłumaczenie                                                                  |
|-----------|---------|------------------------------------------------------------------------------|
| OUT-      | GND     | Wszystko do wspólnej masy                                                    |
| OUT+      | Vin/5V  | ESP może działać tylko na napięciu do 5V 

## Podłączenie Analoga
| Gałka PIN | ESP PIN | Tłumaczenie                                                                  |
|-----------|---------|------------------------------------------------------------------------------|
| GND     | GND       | Wszystko leci do wspólnej masy (np. wszystko jest wpięte do wspolnego Wago)                                                                         |
| +5v     | 3.3v      | Piny cyfrowe esp nie działają  z napięciem powyżej 3.3v                      |
| VRX     | GPIO 0    | Oś X                                                                         |
| VRY     | GPIO 1    | Oś Y                                                                         |

## Podłączenie przycisku
| Gałka PIN | ESP PIN | Tłumaczenie                                                                  |
|-----------|---------|------------------------------------------------------------------------------|
| Nóżka 1   | GPIO2   |                                                                              |
| Nóżka 2   | GND     | Wspólna masa                                                                 |

## Schemat podłączenia
**WAŻNE:** Ten konkretny kontroler oparto o step down Mini360 ale może być to dowolny stepdown przyjmujący napięcie X i zmieniający go na napięcie ok.5V

![Schemat podłączeń](docs/schemat_kontroler.drawio.svg)

## Algorym działania 
### Kontroler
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

### Analog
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
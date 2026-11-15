# Kontroler do robota oparty na esp32

## Potrzebne jest:
- ESP32 (najlepiej c3 super mini bo na nim robimy)
- Gałka analogowa

## Podłączenie
| ESP PIN | Gałka PIN | Tłumaczenie                                                                  |
|---------|-----------|------------------------------------------------------------------------------|
| GND     | GND       | Masa                                                                         |
| +5v     | 3.3v      | Piny cyfrowe esp nie działają  z napięciem powyżej 3.3v                      |
| VRX     | GPIO 0    | Oś X                                                                         |
| VRY     | GPIO 1    | Oś Y                                                                         |
| SW      | GPIO 2    | Jeżeli jest (podłączenie przycisku w gałce,  na razie nic nie robi w kodzie) |
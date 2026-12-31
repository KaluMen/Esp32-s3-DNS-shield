# ESP32 DNS Shield

Mali DNS filter za kućnu mrežu na ESP32-S3. Cilj je da blokira domene za reklame i praćenje i da na web dashboardu prikaže šta se dešava.

## Status

Projekat je u ranoj fazi. Trenutno se ploča samo povezuje na Wi-Fi i ispisuje status na serijski port. DNS filtriranje još ne postoji.

- [x] Faza 0: provera hardvera i alata
- [x] Faza 1: prvi firmware i Wi-Fi
- [ ] Faza 2: DNS proxy (UDP port 53)
- [ ] Faza 3: blocklist
- [ ] Faza 4: statistika i pouzdanost
- [ ] Faza 5: web dashboard
- [ ] Faza 6: integracija u kućnu mrežu

## Hardver

ESP32-S3 sa 16 MB flash i 8 MB PSRAM, USB data kabl i Wi-Fi mreža na 2.4 GHz.

## Pokretanje

Potrebni su VS Code i PlatformIO ekstenzija.

1. Klonirajte repozitorijum.
2. Kopirajte `include/secrets.example.h` u `include/secrets.h`.
3. U `include/secrets.h` upišite ime i lozinku Wi-Fi mreže.
4. Pokrenite Build, Upload i Serial Monitor (115200).

Fajl `include/secrets.h` je u `.gitignore`. Nemojte ga dodavati u Git.

## Ograničenja

DNS filtriranje ne blokira sve reklame, posebno one sa istog domena kao sadržaj. Uređaji koji koriste drugi DNS ili DNS-over-HTTPS zaobilaze filter. Ne izlažite uređaj internetu.

## Licenca

MIT, pogledajte fajl `LICENSE`.

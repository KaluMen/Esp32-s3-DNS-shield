# ESP32 DNS Shield

Mali DNS filter za kućnu mrežu na ESP32-S3, sa web dashboardom. Blokira domene za reklame, praćenje i klađenje.

## Status

Završena je Faza 5. Projekat je u fazi testiranja na pojedinačnim uređajima, pre Faze 6.

- [x] Faza 0: provera hardvera i alata
- [x] Faza 1: prvi firmware i Wi-Fi
- [x] Faza 2: DNS proxy (UDP port 53)
- [x] Faza 3: blocklist
- [x] Faza 4: statistika i pouzdanost
- [x] Faza 5: web dashboard, prijava, blocklist i allowlist
- [ ] Faza 6: integracija u kućnu mrežu

## Mogućnosti

- Prosleđuje dozvoljene upite na `1.1.1.1`.
- Blokira domen i njegove poddomene.
- Dashboard (`/`): statistika i poslednjih 200 upita.
- Domeni (`/add`): blokiranje i dozvoljavanje domena. Pravila se čuvaju na flash-u.
- Web radi na zasebnom jezgru od DNS-a.

## Velika lista

Pre builda pokrenite `python3 tools/make_list.py` (preuzima HaGeZi listu).

## Hardver

ESP32-S3 sa 16 MB flash i 8 MB PSRAM, USB data kabl i Wi-Fi mreža na 2.4 GHz.

## Pokretanje

Potrebni su VS Code i PlatformIO ekstenzija.

1. Klonirajte repozitorijum.
2. Kopirajte `include/secrets.example.h` u `include/secrets.h`.
3. Upišite Wi-Fi podatke, web korisničko ime i dugu lozinku.
4. Pokrenite Build, Upload i Serial Monitor (115200).
5. Rezervišite IP adresu za ESP32 na ruteru i otvorite `http://IP_ADRESA`.
6. Na jednom uređaju podesite DNS na tu adresu.

## Ograničenja

- Ne uklanja YouTube reklame, ni reklame sa istog domena kao sadržaj.
- Drugi DNS, IPv6 DNS, DNS-over-HTTPS i VPN zaobilaze filter.
- Nema TCP DNS, IPv6 ni DNS keša.
- Dashboard radi preko običnog HTTP-a. Ne izlažite uređaj internetu.
- Istorija upita se briše pri restartu.

## Licenca

MIT, pogledajte fajl `LICENSE`.

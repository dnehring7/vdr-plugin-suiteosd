# SuiteOSD — MLD 6.6 / wrynose-ng

Stand: 13.12.2026. **Rezeptkandidat für Pit**, nicht die aktive MLD-Paketquelle.
Das externe GitLab-Layer konnte nicht gelesen oder verändert werden.
Ein echter BitBake-Build in MLD ist noch nicht nachgewiesen.

## Rezept

[meta/recipes-vdr/vdr-plugin-suiteosd/vdr-plugin-suiteosd_git.bb](meta/recipes-vdr/vdr-plugin-suiteosd/vdr-plugin-suiteosd_git.bb)
enthält den vollständigen nativen Rezeptkandidaten für die Integration in
das bestehende MLD-Layer. Wenn dort bereits Pits SuiteOSD-Rezept existiert,
die relevanten Angaben in dieses übernehmen, **kein zweites Rezept für
dasselbe Paket anlegen**.

Quellstand: `e8f35ef4358e05b421ceac40833ede3da36b060b`, SuiteOSD
`0.9.62-dev`; der [bestehende native VDR-2.8-CI-Lauf](https://github.com/hotzenplotz5/vdr-plugin-suiteosd/actions/runs/49098490951)
ist erfolgreich. Das ist keine MLD-Build- oder Hardwareabnahme.
Das Rezept verwendet den gepinnten Quellstand inklusive GPLv3-Lizenzdatei
und Drittanbieter-Nachweisen in `debian/copyright`. Die Lizenzangaben
erklären den vorhandenen Inventarstand; sie ersetzen keine abschließende
Prüfung der Veröffentlichungsrechte. Kein Binärpaket-Upload.

## Build- und Laufzeitvertrag

- Native VDR-Header und `vdr.pc` aus dem MLD-Target-Sysroot; C++17,
  PIC, Cross-Compiler und Cross-pkg-config über den vorhandenen Makefile.
  Die OE-Compiler- und Linkerflags bleiben erhalten.
- Build-Abhängigkeiten: `vdr libpng libjpeg-turbo libwebp librsvg
  gdk-pixbuf curl openssl json-c` (OE-Rezeptnamen; tatsächliche Provider
  im MLD-Layer abgleichen). Keine Debian-Entwicklungspakete im Target.
- Genau eine Pluginbibliothek:
  `${libdir}/vdr/plugins/libvdr-suiteosd.so.<apiversion>`. Der Suffix
  wird nicht fest kodiert. Paketmanager-Abhängigkeit auf VDR ist enthalten.
  Die **MLD-eigene exakte ABI-/Paketversionskopplung** und der normale
  Plugin-Aktivierungs-/Upgradevertrag müssen aus dem vorhandenen MLD-
  Rezept bzw. seiner gemeinsamen Klasse übernommen werden. Der Suffix
  allein verhindert keine inkompatible APT-Paketkombination. Kein erfundener
  ABI-Paketname, kein Ubuntu-`vdr-abi-*` in MLD.
- Kein zusätzliches Programm, keine systemd-Unit, kein eigener Decoder,
  kein CEF, kein verpflichtender VAAPI-, ZapCache-, epgsearch-, mp3-,
  image_next-, TVScraper- oder Suite-Core-Paketzwang. Suite-spezifische
  Netzwerkfunktionen verwenden den bestehenden konfigurierten Core.
  Der lokale VDR bleibt Wiedergabe- und OSD-Owner.
- Kein `COMPATIBLE_MACHINE`-Ausschluss; Architektur und ABI ergeben
  sich aus dem Zielbuild. x86-64 zuerst, ARM/ARM64 erst nach tatsächlichem
  Build und OSD-Test als unterstützt melden. MLD-Ausgabeplugin mit
  TrueColor-OSD prüfen; optionales VAAPI-/ZapCache-Verhalten nicht mit
  der Grundfunktion gleichsetzen.
- Keine automatische Aktivierung des Skins, kein Neustart und keine
  Konfigurations-/Rechteänderung durch dieses Rezept. Die normale MLD-
  Plugin-Verwaltung bleibt maßgeblich.

## Minimaler Test für Pit

Im **bereits eingerichteten MLD-6.6-BitBake-Buildshell** und mit dem in das
tatsächliche Layer übernommenen Rezept:

```bash
bitbake vdr-plugin-suiteosd
```

Danach Paketinhalt, VDR-ABI-/Versionsabhängigkeit und Architektur mit dem
üblichen MLD-Paketwerkzeug prüfen. Für ein Debian-Paket sind
`dpkg-deb -f` (Package, Version, Architecture, Depends) und
`dpkg-deb -c` geeignet. Erwartet wird die eine versionierte Pluginbibliothek
unter dem MLD-VDR-Pluginverzeichnis sowie die automatisch ermittelten
Shared-Library-Abhängigkeiten.

Auf dem Testgerät über die normale MLD-Paketverwaltung installieren und
mit dem vorgesehenen Ausgabeplugin regulär laden. Als erster Test genügen
SuiteOSD im VDR-Menü öffnen, Live-TV/EPG und Aufnahmen aufrufen, mit der
Fernbedienung navigieren, zurück zu Live-TV wechseln. Bitte Paketversion,
VDR-Version/API-Suffix, Architektur, Ausgabeplugin und Ergebnis melden.
Keine echte Timeranlage oder Aufnahmemutation für diesen ersten Smoke-Test.

Status: SOURCE_RECIPE=AVAILABLE, MLD_LAYER_INTEGRATION=NOT_VERIFIED,
MLD_BITBAKE_BUILD=NOT_RUN, MLD_PACKAGE_ABI_DEPENDENCY=NOT_VERIFIED,
MLD_REAL_OSD=NOT_VERIFIED. Die Lizenzentscheidung und der vorhandene
Upstream-CI-Lauf sind davon getrennt.

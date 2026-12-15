// ************************************************************************************************
// Projekt            ECoS / CabControl RailCom Monitor
// Datei              HTMLInfo.h
// Erste Bearbeitung  06.11.2026
// Letzte Veränderung 15.12.2026
// Programmierer      rh
// Status             fertig && operational 
//
// Beschreibung:
// HTML Seitentemplate zur Anzeige der obligatorischen 
// Info über... Seite
//
// Copyright © 2026 by threedots. Alle Rechte vorbehalten.
// 
// Dies ist freie Software: Sie darf weitergegeben und/oder verändert werden gemäß
// der Vorgaben der GNU General Public License, Version 3 oder neuer, die von der 
// Free Software Foundation herausgegeben wurde. Eine Version dieser Lizenz liegt diesem
// Quellcode bei.
// Das Original kann hier nachgelesen werden: https://www.gnu.org/licenses/gpl-3.0.html
// Eine deutsche Übersetzung ist hier verfügbar: https://www.gnu.de/documents/gpl.de.html
//
// ************************************************************************************************
#ifndef INFO_H
#define INFO_H

const char INFO_PAGE[] PROGMEM = R"rawliteral(
<!DOCTYPE html>
<html lang="de">
<head>
  <meta charset="UTF-8">
  <meta name="viewport" content="width=device-width, initial-scale=1.0">
  <link rel="icon" href="data:,">
  <title>ESP32 ECoS / CabControl RailCom Monitor</title>
  <style>%STYLES_CSS%</style>    
</head>
<body>
<div class="container1">
  <h1>Info &uuml;ber<br>ECoS / CabControl<br>RailCom Monitor</h1>
  <div class="description">
    <p>ESP32 ECoS / CabControl RailCom Monitor dient der kontinuierlichen Anzeige aktueller RailCom Daten.</p>
    <p>Der Monitor kann wahlweise die Belegungsdaten aller durch ECoSDetektoren überwachter Gleisabschnitte visualisieren (globales Display), nur die von einem ECoS Detektor überwachten Gleisabschnitte (detektorbezogenes Display) oder aber nur die Belegung eines einzelnen Gleisabschnittes (lokales Display)</p>
    <p></p>
    <b>Version %VERSION% vom %BUILDDATE%</b></p>
    <p>Dies ist freie Software. Sie darf weitergegeben und/oder verändert werden gemäß der Vorgaben der GNU General Public License, Version 3 oder neuer, die von der Free Software Foundation herausgegeben wurde. Eine Version dieser Lizenz liegt dem Quellcode dieser Software bei.</p>
    <p></p>
    <p>Fehlermeldungen oder Anregungen bitte auf Github einstellen.</p>
    <div class="scroll-container">
    <p class="scroll-text">
      Folgende Komponenten und Bibliotheken<br>
      wurden bei der Erstellung des Systems<br>
      verwendet:<br><br>
      Arduino IDE v2.3.11<br>
      Board Package esp32 v3.3.12<br>
      DIYables ESP Webserver Library v1.0.1<br>
      WiFi Library v.3.3.12<br>
      Networking Library v.3.3.12<br>
      Wire Library v3.3.12<br>
      SPI Library v3.3.12<br>
      Adafruit GFX Library v2.0.1<br>
      Adafruit BusIO Library v1.17.4<br>
      Adafruit SSD1306 Library v2.5.18<br>
      Arduino Preferences Library v3.3.12<br>
      ESPCPUTemp Library v0.2.0
    </p>
    </div>
    <p/><p/>
  </div>
  <a href="/index.html" class="nav-link">Home</a>
</div>
<p/>
<div class="container2">
  <div class="description">
    <p>Designed by threedots 2026</p>
  </div>
</div>
</body>
</html>
)rawliteral";

#endif
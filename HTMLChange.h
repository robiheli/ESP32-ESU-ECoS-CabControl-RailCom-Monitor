// ************************************************************************************************
// Projekt            ECoS / CabControl RailCom Monitor
// Datei              HTMLChange.h
// Erste Bearbeitung  06.11.2026
// Letzte Veränderung 27.11.2026
// Programmierer      rh
// Status             fertig && operational 
//
// Beschreibung:
// HTML Landeseite nach erfolgreicher Änderung der Betriebsparameter 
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
#ifndef CHANGE_H
#define CHANGE_H

const char CHANGE_PAGE[] PROGMEM = R"rawliteral(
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
  <h1>Parameter umstellen</h1>
  <div class="description">
    <p>Parameter wurden erfolgreich umgestellt und im NVRAM gesichert.</p>
    <p />
  </div>
  <a href="/" class="nav-link">Home</a>
</div>
<p>
<div class="container2">
  <div class="description">
    <p>Designed by threedots 2026</p>
  </div>
</div>
</body>
</html>
)rawliteral";
#endif
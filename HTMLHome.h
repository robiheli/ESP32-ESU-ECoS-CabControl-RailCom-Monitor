// ************************************************************************************************
// Projekt            ECoS / CabControl RailCom Monitor
// Datei              HTMLHome.h
// Erste Bearbeitung  06.11.2026
// Letzte Veränderung 11.12.2026
// Programmierer      rh
// Status             fertig & operational
//
// Beschreibung:
// HTML Seitentemplate für die Startseite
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
#ifndef HOME_H
#define HOME_H

const char HOME_PAGE[] PROGMEM = R"rawliteral(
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
    <h1>ECoS / CabControl RailCom Monitor</h1>
    <div class="description">
      <p>Funktionsauswahl über eine der nachfolgenden Schaltflächen:</p>
      <p/>
    </div>
    <ul class="nav-menu">
      <li class="nav-item">
        <a href="/cnf" class="nav-link">Parameter umstellen</a>
      </li>
      <li class="nav-item">
        <a href="/dsp" class="nav-link">RailCom Anzeige</a>
      </li>
      <li class="nav-item">
        <a href="/grf" class="nav-link">RailCom Grafik</a>
      </li>
      <li class="nav-item">
        <a href="/inf" class="nav-link">Info über ...</a>
      </li>
      <li class="nav-item">
        <a href="/pwroff" class="nav-link">Ausschalten</a>
      </li>
      <li class="nav-item">
        <a href="/rst" class="nav-link">System Neustart</a>
      </li>
    </ul>
  </div>
<p/><p/>
<div class="container2">
  <div class="description">
    <p>Designed by threedots 2026</p>
  </div>
</div>
</body>
</html>
)rawliteral";
#endif
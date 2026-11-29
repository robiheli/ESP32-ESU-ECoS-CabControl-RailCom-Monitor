// ************************************************************************************************
// Projekt            ECoS / CabControl RailCom Monitor
// Datei              HTMLDisplay.h
// Erste Bearbeitung  24.02.2026
// Letzte Veränderung 27.11.2026
// Programmierer      rh
// Status             fertig && operational 
//
// Beschreibung:
// HTML Seitentemplate zur Anzeige der globalen RailCom Daten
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
#ifndef RCDISPLAY_H
#define RCDISPLAY_H

const char DISPLAY_PAGE[] PROGMEM = R"rawliteral(
<!DOCTYPE html>
<html lang="de">
<head>
  <meta charset="UTF-8">
  <meta name="viewport" content="width=device-width, initial-scale=1.0">
  <meta http-equiv="refresh" content="%REFRESHCYCLE%">
  <link rel="icon" href="data:,">
  <title>ESP32 ECoS / CabControl RailCom Monitor</title>
  <style>%STYLES_CSS%</style>    
  <script>
    window.onload = function() {
      element = document.getElementById("dccScroller");
      if (element && element.scrollHeight > element.clientHeight) {
        element.scrollTop = element.scrollHeight;
        }
    };

  </script>
</head>
<body>
<div class="container1">
  <h1>RailCom Belegtanzeige %RAILCOMMODUS%</h1>
  <div class="scroller" id="RailCom">
    %RAILCOMDATA%
  </div>
  <div>&nbsp;</div>
  <a href="/index.html" class="nav-link">Home</a>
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
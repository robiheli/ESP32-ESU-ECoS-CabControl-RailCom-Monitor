// ************************************************************************************************
// Projekt            ECoS / CabControl RailCom Monitor
// Datei              HTMLGrafik.h
// Erste Bearbeitung  30.11.2026
// Letzte Veränderung 07.12.2026
// Programmierer      rh
// Status             fertig && operational 
//
// Beschreibung:
// HTML Seitentemplate zur grafischen Anzeige von RailCom Daten im Web-Interface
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
#ifndef RCGRAFIKDISPLAY_H
#define RCGRAFIKDISPLAY_H

const char iconLokVor [] PROGMEM = R"rawliteral(data:image/webp;base64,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)rawliteral";

const char iconLokRueck [] PROGMEM = R"rawliteral(data:image/webp;base64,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)rawliteral";

const char iconLokIdle [] PROGMEM = R"rawliteral(data:image/png;base64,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)rawliteral";

const char GRAFIK_PAGE[] PROGMEM = R"rawliteral(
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
  <h1>grafische RailCom Daten Anzeige</h1>
  <div class="scroller" id="RailCom">
   	   <p style="font-size: 24px; margin-block-start: 0px; margin-block-end: 0px; font-weight: bolder; color: #008800;">[%DETID%,%PORTID%] %LOKNAME%</p>
       <p><img src="%LOKICON%" width=50% height=auto><text style="font-size: 28px; font-weight: bolder; color: #008800; align: right;">%GESCHWINDIGKEIT% km/h</text></p>
       <p><text style="font-size: 16px; color: #008800;"><br>Lok-ID %LOKID%,<br> DCC Adresse %DCCADDR%,<br>%VERBUND%Mehrfachtraktion,<br>Aufgleisrichtung %PHASE%</text></p>
   	  <p style="font-size: 24px; margin-block-start: 0px; margin-block-end: 12px; font-weight: bolder; color: #008800;">Funktionen F0..F31</p>
      <div class="fugrid" style="margin-left: 0px; font-size: 10px;">
        <div class="fugrid-cell"><br>0</div><div><input type="checkbox" id="f0" %F0CHK% read-only></div>
        <div class="fugrid-cell"><br>1</div><div><input type="checkbox" id="f1" %F1CHK% read-only></div>
        <div class="fugrid-cell"><br>2</div><div><input type="checkbox" id="f2" %F2CHK% read-only></div>
        <div class="fugrid-cell"><br>3</div><div><input type="checkbox" id="f3" %F3CHK% read-only></div>
        <div class="fugrid-cell"><br>4</div><div><input type="checkbox" id="f4" %F4CHK% read-only></div>
        <div class="fugrid-cell"><br>5</div><div><input type="checkbox" id="f5" %F5CHK% read-only></div>
        <div class="fugrid-cell"><br>6</div><div><input type="checkbox" id="f6" %F6CHK% read-only></div>
        <div class="fugrid-cell"><br>7</div><div><input type="checkbox" id="f7" %F7CHK% read-only></div>
        <div class="fugrid-cell"><br>8</div><div><input type="checkbox" id="f8" %F8CHK% read-only></div>
        <div class="fugrid-cell"><br>9</div><div><input type="checkbox" id="f9" %F9CHK% read-only></div>
        <div class="fugrid-cell"><br>10</div><div><input type="checkbox" id="f10" %F10CHK% read-only></div>
        <div class="fugrid-cell"><br>11</div><div><input type="checkbox" id="f11" %F11CHK% read-only></div>
        <div class="fugrid-cell"><br>12</div><div><input type="checkbox" id="f12" %F12CHK% read-only></div>
        <div class="fugrid-cell"><br>13</div><div><input type="checkbox" id="f13" %F13CHK% read-only></div>
        <div class="fugrid-cell"><br>14</div><div><input type="checkbox" id="f14" %F14CHK% read-only></div>
        <div class="fugrid-cell"><br>15</div><div><input type="checkbox" id="f15" %F15CHK% read-only></div>
        <div class="fugrid-cell"><br>16</div><div><input type="checkbox" id="f16" %F16CHK% read-only></div>
        <div class="fugrid-cell"><br>17</div><div><input type="checkbox" id="f17" %F17CHK% read-only></div>
        <div class="fugrid-cell"><br>18</div><div><input type="checkbox" id="f18" %F18CHK% read-only></div>
        <div class="fugrid-cell"><br>19</div><div><input type="checkbox" id="f19" %F19CHK% read-only></div>
        <div class="fugrid-cell"><br>20</div><div><input type="checkbox" id="f20" %F20CHK% read-only></div>
        <div class="fugrid-cell"><br>21</div><div><input type="checkbox" id="f21" %F21CHK% read-only></div>
        <div class="fugrid-cell"><br>22</div><div><input type="checkbox" id="f22" %F22CHK% read-only></div>
        <div class="fugrid-cell"><br>23</div><div><input type="checkbox" id="f23" %F23CHK% read-only></div>
        <div class="fugrid-cell"><br>24</div><div><input type="checkbox" id="f24" %F24CHK% read-only></div>
        <div class="fugrid-cell"><br>25</div><div><input type="checkbox" id="f25" %F25CHK% read-only></div>
        <div class="fugrid-cell"><br>26</div><div><input type="checkbox" id="f26" %F26CHK% read-only></div>
        <div class="fugrid-cell"><br>27</div><div><input type="checkbox" id="f27" %F27CHK% read-only></div>
        <div class="fugrid-cell"><br>28</div><div><input type="checkbox" id="f28" %F28CHK% read-only></div>
        <div class="fugrid-cell"><br>29</div><div><input type="checkbox" id="f29" %F29CHK% read-only></div>
        <div class="fugrid-cell"><br>30</div><div><input type="checkbox" id="f30" %F30CHK% read-only></div>
        <div class="fugrid-cell"><br>31</div><div><input type="checkbox" id="f31" %F31CHK% read-only></div>
      </div>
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
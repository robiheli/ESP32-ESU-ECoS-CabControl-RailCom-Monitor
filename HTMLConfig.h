// ************************************************************************************************
// Projekt            ECoS / CabControl RailCom Monitor
// Datei              HTMLConfig.h
// Erste Bearbeitung  06.11.2026
// Letzte Veränderung 05.12.2026
// Programmierer      rh
// Status             fertig & operational
//
// Beschreibung:
// HTML Seitentemplate für die Konfigurationsseite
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
#ifndef CONFIG_H
#define CONFIG_H

const char CONFIG_PAGE[] PROGMEM = R"rawliteral(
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
       <form form action="/chg" method="POST">
         <div class="wrapper">
           <div class="box">ICU IP Adresse</div>
           <div class="numbox"><input id="ICUIP" name="ICUIP" value=%ICUIPADRESSE%></div>
           <div class="box">eigene IP Adresse</div>
           <div class="numbox">%IPADRESSE%</div>
           <div class="box">MAC Adresse</div>
           <div class="numbox">%MACADRESSE%</div>
           <div class="box">SSID</div>
           <div class="numbox">%WLANSSID%</div>
           <div class="box">RSSI</div>
           <div class="numbox">%WLANRSSI% dBm</div>
           <div class="box">Hostname</div>
           <div class="numbox"><input id="Host" name="Host" value="%HOSTNAME%"></div>
           <div class="box">&nbsp;</div>
           <div class="box"></div>
           <div class="box">Display Kontrast</div>
           <div class="numbox"><input id="DspCon" name="DspCon" value="%DISPLAYKONTRAST%"></div>
           <div class="box">&nbsp;</div>
           <div class="box"></div>
           <div class="box">Betriebsmodus</div>
           <div class="numbox">
             <select name="Betriebsmodus" id="Betriebsmodus"> 
               <option value=1 %MODUSGLOBAL%>alle Gleisabschnitte</option>
               <option value=2 %MODUSDETECTOR%>ein ECoS Detektor</option>
               <option value=3 %MODUSLOKAL%>ein Gleisabschnitt</option>
             </select>
           </div>
           <div class="box">PoV Modus</div>
           <div class="numbox">
             <select name="Povmodus" id="Povmodus"> 
               <option value=1 %POVMODUSFS%>aus Sicht FS1</option>
               <option value=2 %POVMODUSVIEW%>aus Betrachtersicht</option>
             </select>
           </div>
           <div class="box">Detektor ID</div>
           <div class="numbox"><input id="DetID" name="DetID" value="%DETEKTORID%"></div>
           <div class="box">Detektor Port</div>
           <div class="numbox"><input id="DetPort" name="DetPort" value="%DETEKTORPORT%"></div>
           <div class="box"></div>
           <div class="box"></div>
           <div class="box">Refresh Zyklus [ms]</div>
           <div class="numbox"><input id="RefZyklus" name="RefZyklus" value="%REFRESHZYKLUS%"></div>
           <div class="box">OLED Zyklus [ms]</div>
           <div class="numbox"><input id="OledZyklus" name="OledZyklus" value="%OLEDZYKLUS%"></div>
           <div class="box">ICU Datenanzeige</div>
           <div class="numbox"><input id="ICUDaten" name="ICUDaten" value="%ICUDATEN%"></div>
           <div class="box"></div>
         </div>
        <p/>
        <p/>
        <input type="submit" class="nav-link2" value="&Uuml;bernehmen">
   </form>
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
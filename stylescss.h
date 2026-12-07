// ************************************************************************************************
// Projekt            ECoS / CabControl RailCom Monitor
// Datei              stylescss.h
// Erste Bearbeitung  06.11.2026
// Letzte Veränderung 20.11.2026
// Programmierer      rh
// Status             fertig & operational 
//
// Beschreibung:
// styles.css zur Einbindung in die jeweiligen HTML Seiten  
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
#ifndef STYLESCSS_H
#define STYLESCSS_H

const char STYLES_CSS[] PROGMEM = R"rawliteral(
    body {
      font-family: Arial, sans-serif;
      text-align: center;
      margin: 20px;
      background-color: #f5f5f5;
    }
    .container1 {
      max-width: 400px;
      margin: 0px auto;
      background-color: #f0f0cc;
      padding: 30px;
      border-radius: 10px;
      box-shadow: 0 4px 6px rgba(0, 0, 0, 0.1);
    }
    .container2 {
      max-width: 440px;
      margin: 0px auto;
      background-color: #f0f0cc;
      padding: 10px;
      border-radius: 10px;
      box-shadow: 0 4px 6px rgba(0, 0, 0, 0.1);
    }
    h1 {
      color: #333;
      margin-top: 0px;
      margin-bottom: 10px;
    }
    .nav-menu {
      list-style: none;
      padding: 0;
      margin: 0;
    }
    .nav-item {
      margin: 15px 0;
    }
    .nav-link {
      display: inline-block;
      padding: 15px 30px;
      text-decoration: none;
      background-color: #f59e0b;
      color: white;
      border-radius: 5px;
      font-size: 16px;
      min-width: 160px;
      transition: background-color 0.3s;
    }
    .nav-link:hover {
      background-color: #f4b74e;
    }
    .nav-link2 {
      border: 0px;
      display: inline-block;
      padding: 15px 30px;
      text-decoration: none;
      background-color: #f59e0b;
      color: white;
      border-radius: 5px;
      font-size: 16px;
      min-width: 220px;
      transition: background-color 0.3s;
    }
    .nav-link2:hover {
      background-color: #f4b74e;
    }
    .description {
      color: #666;
      font-size: 14px;
    }
    .scroller
    {
      font-family: "Courier New", Courier, monospace;
      font-size: 14px;
      border: 1px solid; 
      border-radius: 8px;
      border-color: #666;
      padding: 10px;
      text-align: left;
      white-space: nowrap;
      color: #008800;
      background-color: #f0f0cc;
      max-width: 400px;
      height: 400px;
      overflow-x: auto;
      overflow-y: auto;
    }
   select {
      color: #666;
      font-size: 14px;
      width: 125px;
    }
    input {
      color: #666;
      width: 117px;
    }
    .wrapper {
      max-width: 280px;
      margin: 10px auto;
      display: grid;
      grid-template-columns: 55% 45%;
      grid-gap: 2px;
      color: #666;
    }
    .wrapper2 {
      max-width: 280px;
      margin: 10px auto;
      display: grid;
      grid-template-columns: 65% 25% 10%;
      grid-gap: 4px;
      color: #666;
    }
    .wrapper3 {
      max-width: 280px;
      margin: 10px auto;
      display: grid;
      grid-template-columns: 20% 20% 20% 20% 20%;
      grid-gap: 5px;
      color: #666;
    }
    .box {
      text-align: left;
    }
    .numbox {
      text-align: right;
    }

    .scroll-container {
      height: 70px;
      overflow: hidden;
    }

    .scroll-text {
      display: inline-block;
      white-space: nowrap;
      animation: scrollUp 5s linear infinite;
      animation-duration: 12s;
    }

    @keyframes scrollUp {
      0% { transform: translateY(30%); }
      100% { transform: translateY(-100%); }
    }

    canvas {
      border: 1px solid; 
      border-radius: 8px;
      background-color: #f0f0cc;
    }

    .fugrid {
      max-width: 384px;
      margin: 0px auto;
      display: grid;
      grid-template-columns: 4% 9% 4% 9% 4% 9% 4% 9% 4% 9% 4% 9% 4% 9% 4% 7%;
      grid-gap: 0px;
      color: #008800;
    }
    .fugrid-cell:nth-child(odd) {
      height: 20px;
      justify-self: flex-end;
      align-items: self-end;
    }
    input[type="checkbox"]:read-only {
      opacity: 1;
      pointer-events: none;
      width: 18px;
      height: 18px;
      margin: 2px;
      color: #008800;
      accent-color: #008800;
      background-color: #008800;
    }
)rawliteral";

#endif
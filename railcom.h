// ************************************************************************************************
// Projekt            ECoS / CabControl RailCom Monitor
// Datei              railcom.h
// Bearbeiter         rh 
// erste Erstellung   24.10.2026
// letzte Bearbeitung 03.12.2026
// Status             fertig & operational
//
// In den Funktionen dieser Datei erfolgt die Verarbeitung der gesammelten RailCom Daten der 
// ECoS / CabControl. 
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
#ifndef _RAILCOM_H
#define RAILCOM_H

// **************************************************************************************
// Funktion zum Anfügen oder Entfernen eines Fahrzeugs aus der Lok Liste
//
void aktualisiereECoSLokListe (uint16_t lokID, String strAktion)
{
  uint8_t i = 0;
  uint8_t j = 0; 

  if (strAktion == "appended")
  {
     //
     // Eine neues Fahrzeug wurde der Lokliste hinzugefügt, also einfach anhängen
     // und EVENT Benachrichtigung aktivieren
     //
     arLokDaten[anzLoks].lokID = lokID;
     anzLoks++;
     sendeBefehl ("request (" + String (lokID) + ",view,attribute[name],attribute[addr],attribute[dir],attribute[multi],attribute[realspeed],attribute[funcset])");

     return;
  }
  else if (strAktion == "removed")
  {
     //
     // Ein Fahrzeug wurde aus der Lokliste entfernt
     //

     //
     // noch vorhandenen Eintrag suchen
     //
     while ((arLokDaten[i].lokID != lokID) && (i < anzLoks))
     {
        i++;
     } 
     //
     // gefundenen Eintrag mit Nachfolger überschreiben und Lok Liste aufrücken
     //
     if (i < anzLoks)
     {
       for (j = i; j < anzLoks - 1; j++)
       {
          arLokDaten[j] = arLokDaten[j + 1]; 
       }
     }
     else 
     {
       j = anzLoks - 1;
     }
     arLokDaten[j] = {0,"",0,0,0,0,0,""};
     anzLoks--; 
  }
}  // **** Ende von  void aktualisiereECoSLokListe (...)  ****************


// **************************************************************************************
// Funktion zum Aktualisieren des RC Status eines ECoS Detektor Ports
// strDaten enthält durch Komma getrennt PortID, DCC-Addr und Aufgleisrichtung
//
void aktualisiereECoSDetektorRCDaten  (uint16_t numDetID, String strDaten)
{
  uint8_t  numSubID   = 0;
  uint16_t numDccAddr = 0;
  uint8_t  numPhase   = 255;
  uint8_t  idx        = 0;

  numSubID   = strDaten.substring (0, strDaten.indexOf(",")).toInt ();
  strDaten   = strDaten.substring (strDaten.indexOf (",") + 1);
  numDccAddr = strDaten.substring (0, strDaten.indexOf(",")).toInt ();
  numPhase   = strDaten.substring (strDaten.indexOf (",") + 1).toInt ();
  //
  // Eintrag im Statusarray suchen
  //
  while (idx < anzECoSDetektorenRailCom)
  {
    if ((arRailComDaten[idx].detID == numDetID) && (arRailComDaten[idx].detSubID == numSubID))
    {
      break;
    }
    idx++;
  }

  //
  // gefundenen Eintrag im Statusarray aktualisieren
  //
  if (idx < anzECoSDetektorenRailCom)
  { 
    //
    // Portnummer, DCC Adresse und Aufgleisrichtung übernehmen
    //
    arRailComDaten[idx].dccAddr  = numDccAddr;
    arRailComDaten[idx].detPhase = numPhase; 
  }
}  // **** Ende von  void aktualisiereECoSDetektorRCDaten (...)  ****************


// **************************************************************************************
// Funktion zum Aktualisieren der Lok Liste
//
void aktualisiereLokListe (uint16_t numLokID, String strAttribut, String strWert)
{
  uint8_t idx = 0;
  //
  // Eintrag im Statusarray aktualisieren
  //
  while ((arLokDaten[idx].lokID != numLokID) && (idx < anzLoks))
  {
    idx++;
  }
  if (idx == anzLoks)
  {
    return;
  }
  if (strAttribut == "name")
  {
    arLokDaten[idx].lokName = strWert;
  }
  else if (strAttribut == "addr")
  {
    arLokDaten[idx].dccAddr = strWert.toInt();
  }
  else if (strAttribut == "dir")
  {
    arLokDaten[idx].lokRichtung = strWert.toInt();
  }
  else if (strAttribut == "active")
  {
    arLokDaten[idx].lokAktiv = strWert.toInt();
  }
  else if (strAttribut == "multi")
  {
    arLokDaten[idx].lokVerbund = strWert.toInt();
  }
  else if (strAttribut == "realspeed")
  {
    arLokDaten[idx].lokGeschwindigkeit = strWert.toInt(); 
  }
  else if (strAttribut == "funcset")
  {
    arLokDaten[idx].funcSet = strWert;
  }
}  // **** Ende von  void  aktualisiereLokListe (...)  ****************


structLokDaten holeLokDaten (uint16_t dccAddr)
{
  uint8_t idx = 0;
  structLokDaten lokDaten = {0,"",0,0,0,0,0,""};

  while (idx < anzLoks)
  {
    if (arLokDaten[idx].dccAddr == dccAddr)
    {
      return (arLokDaten[idx]);
    }
    idx++;
  }
  return (lokDaten);
}  // **** Ende von  void holeLokDaten (...)  ****************


void verarbeiteECoSRailComDaten ()
{
  //
  // REPLY Antwortmeldung verarbeiten
  //
  //    "<REPLY get(1,status)>"
  //    "<REPLY get(10,size)>"
  //    "<REPLY queryObjects(10)>"
  //    "<REPLY get(" && ",name,addr,dir,active,realspeed,multi)>"
  //    "<REPLY get(26,size)>"
  //    "<REPLY queryObjects(26)>"
  //    "<REPLY get(" &&  "railcom)>"
  if (strECoSDatenpaket.indexOf ("<REPLY ") == 0)
  {
    if (strECoSDatenpaket.indexOf ("<END 0 (OK)>") > 0)
    {
      //
      // Antwort-Dispatcher: worauf wurde von ECoS / CabControl geantwortet
      //
      // Basisobjekt Systemstatus Gleissignal GO / STOP
      //    <REPLY get(1,status)>
      //    1 status[STOP]
      //    <END 0 (OK)>
      // oder
      //    <REPLY get(1,status)>
      //    1 status[GO]
      //    <END 0 (OK)>
      // 
      // Anzahl registrierter Objekte im Lok Manager
      // "<REPLY get(10,size)>"
      // "<REPLY queryObjects(10)>"
      // "<REPLY get(" && ",name,addr,dir,active,realspeed,multi)>"
      // "<REPLY get(26,size)>"
      // "<REPLY queryObjects(26)>"
      // "<REPLY get(" &&  "railcom)>"
      strECoSDatenpaket = "";
      return;
    }
    else
    {
       //
       // Fehler bei Verarbeitung, Paket ignorieren
       // 
       strECoSDatenpaket = "";
       return;
    }
  } 
  //
  // EVENT Benachrichtigung verarbeiten
  // Systemstatus (fertig)
  //     <EVENT 1>
  //     1 status2[NONE]
  //     1 status[STOP]
  //     <END 0 (OK)>
  //
  // Rückmelde Ereignis Belegtmeldung
  //     <EVENT 2xx> (wird nicht ausgewertet)
  //     2xx state[0x0] Ports sind bitweise codiert
  //     <END 0 (OK)>
  //     ECoS Detektor 50098                  50094
  //     RailCom Port    1   2   3   4          1    5     9   13   
  //     Bit Wert dez.   1   2   4   8          1   16   256   4096
  //     Bit Wert hex    1   2   4   8          1   10   100   1000
  //
  // Rückmelde Ereignis RailCom Daten
  //     <EVENT 2xx> (fertig)
  //     2xx railcom[0,0,0]
  //     <END 0 (OK)>
  //  oder
  //     <EVENT 3xx> (fertig)
  //     3xx railcom[0,0,0]
  //     <END 0 (OK)>
  //
  // Rückmelde Ereignisse Fahrzeug Daten
  //     <EVENT 1xxxx>
  //     1xxx realspeed[spd]
  //     <END 0 (OK)>
  if (strECoSDatenpaket.indexOf ("<EVENT ") == 0)
  {
    if (strECoSDatenpaket.indexOf ("<END 0 (OK)>") > 0)
    {
      //
      // EVENT-Dispatcher: was hat die ECoS / CabControl gemeldet
      //
      if (strECoSDatenpaket.indexOf ("<EVENT 1>") >= 0)
      {
        // 
        // Systemstatus Änderung GO / STOP
        //
        String strHilf = strECoSDatenpaket.substring (strECoSDatenpaket.indexOf("[") + 1, strECoSDatenpaket.indexOf("]"));
        numICUAktiv = (strHilf == "GO") ? 1 : 0;
        strECoSDatenpaket = "";
        return;
      }
      else if ((strECoSDatenpaket.indexOf ("<EVENT 26>") >= 0) && (strECoSDatenpaket.indexOf ("railcom[") >= 0))
      {
        //
        // Meldung des Feedback Managers über Änderung der ECoS RailCom Detektoren
        //
        strECoSDatenpaket = "";
        return;
      } 
      else if (((strECoSDatenpaket.indexOf ("<EVENT 2") >= 0) && (strECoSDatenpaket.indexOf ("railcom[") >= 0)) ||
               ((strECoSDatenpaket.indexOf ("<EVENT 3") >= 0) && (strECoSDatenpaket.indexOf ("railcom[") >= 0)))
      {
        //
        // RailCom Meldung eines ECoS RailCom Detektors
        //
        uint16_t numDetID = 0;
        uint16_t dccAddr  = 0;
        String   strDaten = "";
        
        strDaten = strECoSDatenpaket.substring (strECoSDatenpaket.indexOf("\n") + 1);
        strDaten.trim();
        numDetID = strDaten.substring(0,strDaten.indexOf(" ")).toInt();
        strDaten = strDaten.substring (strDaten.indexOf("[") + 1, strDaten.indexOf("]"));
        aktualisiereECoSDetektorRCDaten (numDetID, strDaten);
        //
        // Lokdaten ergänzen
        //
        dccAddr = strDaten.substring(strDaten.indexOf(",") + 1).toInt();
      
        strECoSDatenpaket = "";
        return;
      }
      else if ((strECoSDatenpaket.indexOf ("<EVENT 10>") >= 0) && (strECoSDatenpaket.indexOf ("msg[LIST_CHANGED") >= 0)) 
      { 
        uint16_t locoID = 0;
        String strAktion = "";
        //
        // RailCom Meldung des Lok Managers über hinzugefügtes bzw. entferntes Fahrzeug aus der Lokliste
        //
        strECoSDatenpaket = strECoSDatenpaket.substring (strECoSDatenpaket.indexOf ("]") + 1, strECoSDatenpaket.length());
        strECoSDatenpaket.trim();
        strECoSDatenpaket = strECoSDatenpaket.substring (0, strECoSDatenpaket.indexOf ("\n"));
        locoID    = strECoSDatenpaket.substring (0, strECoSDatenpaket.indexOf (" ")).toInt();
        strAktion = strECoSDatenpaket.substring (strECoSDatenpaket.indexOf (" ") + 1);
        strAktion.trim();
        aktualisiereECoSLokListe (locoID, strAktion);
        strECoSDatenpaket = "";
        return;
      }
      else if ((strECoSDatenpaket.indexOf ("<EVENT 1") >= 0) && ((strECoSDatenpaket.indexOf ("name[")      >= 0) ||
                                                                 (strECoSDatenpaket.indexOf ("addr[")      >= 0) ||
                                                                 (strECoSDatenpaket.indexOf ("dir[")       >= 0) ||
                                                                 (strECoSDatenpaket.indexOf ("multi[")     >= 0) ||
                                                                 (strECoSDatenpaket.indexOf ("realspeed[") >= 0) ||
                                                                 (strECoSDatenpaket.indexOf ("funcset[")   >= 0)))
      {
        //
        // RailCom Meldung des mit Lok ID spezifizierten Fahrzeugs 
        //
        uint16_t numLokID     = 0;
        String   strDaten     = "";
        String   strAttribut  = "";
        String   strWert      = "";
        
        strDaten = strECoSDatenpaket.substring (strECoSDatenpaket.indexOf("\n") + 1);
        strDaten.trim();
        numLokID    = strDaten.substring(0,strDaten.indexOf(" ")).toInt();
        strAttribut = strDaten.substring (strDaten.indexOf(" "), strDaten.indexOf("["));
        strAttribut.trim();
        strWert     = strDaten.substring (strDaten.indexOf("[") + 1, strDaten.indexOf("]"));
        aktualisiereLokListe (numLokID, strAttribut, strWert);

        strECoSDatenpaket = "";
        return;
      }
    }
    else
    {
       //
       // Fehler bei Verarbeitung, Paket ignorieren
       // 
       strECoSDatenpaket = "";
    }
  }
}  // **** Ende von  void verarbeiteECoSRailComDaten ()  ****************
 
#endif
/*
 * Fahrzeug.cpp
 *
 *  Created on: Nov 3, 2025
 *      Author: ilkesayki
 */

#include "Fahrzeug.h"
#include <iostream>
#include <string>
#include <iomanip>


extern double dGlobaleZeit;


int Fahrzeug::p_iMaxID = 0;

//Name Constructor
Fahrzeug::Fahrzeug(std::string name)
// Initialization List: (RAII).
    : p_iID(++p_iMaxID),
      p_sName(name),
      p_dMaxGeschwindigkeit(0.0), //all simulation data to zero
      p_dGesamtStrecke(0.0),
      p_dGesamtZeit(0.0),
      p_dZeit(0.0)
{
    std::cout << "--> Erzeuge Fahrzeug: ID=" << p_iID << ", Name=\"" << p_sName << "\"" << std::endl;
}

// Speed Constructor
Fahrzeug::Fahrzeug(std::string name, double maxGeschwindigkeit)
    : p_iID(++p_iMaxID),
      p_sName(name),
      p_dMaxGeschwindigkeit(maxGeschwindigkeit > 0.0 ? maxGeschwindigkeit : 0.0), // ensures speed is non-negative (Input validation).
      p_dGesamtStrecke(0.0),
      p_dGesamtZeit(0.0),
      p_dZeit(0.0)
{
    std::cout << "--> Erzeuge Fahrzeug: ID=" << p_iID << ", Name=\"" << p_sName << "\" (MaxGeschw. Konstruktor)" << std::endl;
}

// Virtual Destructor
Fahrzeug::~Fahrzeug() {
    std::cout << "<-- Lösche Fahrzeug: ID=" << p_iID << ", Name=\"" << p_sName << "\"" << std::endl;
}

void Fahrzeug::vKopf() {
	//the output table
    std::cout << std::resetiosflags(std::ios::right)
              << std::resetiosflags(std::ios::left);

    // column titles
    std::cout << std::setw(4) << std::left << "ID"
              << std::setw(15) << "Name"
              << std::setw(20) << "MaxGeschwindigkeit"
              << std::setw(15) << "Gesamtstrecke"
              << std::setw(15) << "Verbrauch(L)"
              << std::setw(15) << "Tankinhalt(L)"
              << std::setw(10) << "Akt.Geschw."
              << std::endl;

    // separator line.
    std::cout << std::setw(4) << std::setfill('-') << ""
              << std::setw(15) << ""
              << std::setw(20) << ""
              << std::setw(15) << ""
              << std::setw(15) << ""
              << std::setw(15) << ""
              << std::setw(10) << ""
              << std::setfill(' ')
              << std::endl;
}

//virtual output
void Fahrzeug::vAusgeben(std::ostream& o) const { //ostream& for operator<<
    o << std::setiosflags(std::ios::left);


    o << std::setw(4) << p_iID
      << std::setw(15) << p_sName;


    o << std::setiosflags(std::ios::right)
      << std::fixed << std::setprecision(2);


    o << std::setw(7) << p_dMaxGeschwindigkeit
      << std::setw(20) << p_dGesamtStrecke;
/*
    //blankspaces
    o << std::setw(5) << ""
      << std::setw(10) << ""
      << std::setw(10) << "";
*/
    // Resets flags
    o << std::resetiosflags(std::ios::left)
      << std::resetiosflags(std::ios::right)
      << std::setprecision(0);
}

// Speed Function (4.3.3)
double Fahrzeug::dGeschwindigkeit() const {
	// overridden in fahrrad for dynamic speed calculation
    return p_dMaxGeschwindigkeit;
}

void Fahrzeug::vSimulieren() {

    if (p_dZeit >= dGlobaleZeit) {
        return;
    }

    double dZeitIntervall = dGlobaleZeit - p_dZeit;

    double dStreckeIntervall = dGeschwindigkeit() * dZeitIntervall;


    p_dGesamtStrecke += dStreckeIntervall;
    p_dGesamtZeit += dZeitIntervall;
    p_dZeit = dGlobaleZeit;
}


//assignment operator
Fahrzeug& Fahrzeug::operator=(const Fahrzeug& other) {
    if (this == &other) {
        return *this;
    }

    // Only copies name | ID is also cannot copied cuz its const
    this->p_sName = other.p_sName;

    //distance, time, speed NOT copied
    return *this;
}

//output operator
std::ostream& operator<<(std::ostream& o, const Fahrzeug& fzg) {
    fzg.vAusgeben(o); //Polymorphism
    return o;
}

//comparison operator
bool Fahrzeug::operator<(const Fahrzeug& other) const {

    return p_dGesamtStrecke < other.p_dGesamtStrecke;
}

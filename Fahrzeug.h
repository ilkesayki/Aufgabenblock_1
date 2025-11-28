/*
 * Fahrzeug.h
 *
 *  Created on: Nov 3, 2025
 *      Author: ilkesayki
 */

#ifndef FAHRZEUG_H_
#define FAHRZEUG_H_

#include <iostream>
#include <string>
#include <iomanip>


extern double dGlobaleZeit;

class Fahrzeug {
private:
    static int p_iMaxID; //for unique ID generation

protected:

    const int p_iID;
    std::string p_sName;


    double p_dMaxGeschwindigkeit;
    double p_dGesamtStrecke;	//km
    double p_dGesamtZeit;		//h
    double p_dZeit;				//processed time

public:

    Fahrzeug(std::string name = "");
    Fahrzeug(std::string name, double maxGeschwindigkeit);


    virtual ~Fahrzeug(); // virtual for polymorphic memory cleanup (importent for the unterklassen)


    Fahrzeug(const Fahrzeug&) = delete;			//enforce single ownership/prevents duplication(Smart Pointers)
    Fahrzeug& operator=(const Fahrzeug& other);	//output operator (copies only name)

    //gives access to get p_iID and p_sName from protected
    int getID() const { return p_iID; }
    const std::string& getName() const { return p_sName; }


    bool operator<(const Fahrzeug& other) const;


    virtual double dGeschwindigkeit() const;		//can be override from Fahrrad unterklasse
    virtual void vAusgeben(std::ostream& o) const; 	//polymorphic output function can be override
    virtual void vSimulieren();						//main function for simulation override from PKW to
    												//use tank capacity and remaining fuel

    // Static Header output function(Creates table)
    static void vKopf();
};

// non-member output operator (for polymorphic output).
std::ostream& operator<<(std::ostream& o, const Fahrzeug& fzg);

#endif /* FAHRZEUG_H_ */

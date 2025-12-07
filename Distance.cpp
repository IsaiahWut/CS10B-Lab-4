#include <iostream>
#include <cmath>
using namespace std;

#include "Distance.h"


Distance::Distance(){
    _feet = 0;
    _inches = 0.0;
}

/* Constructs a distance of ft feet and in inches.
        Calls the init() helper function to convert negative inches to positive
        and any excess inches to feet.
*/

Distance::Distance(unsigned ft, double in){
    _feet = ft;
    _inches = in;
    init();
    
}

/* Constructs a distance of 0 ft and in inches.
        Calls the init() helper function to convert negative inches to positive
        and any excess inches to feet.
*/
Distance::Distance(double in){
    _feet = 0;
    _inches = in;
    init();
}

/* Returns just the feet portion of the Distance
*/
unsigned Distance::getFeet() const{
    return _feet;
}

/* Returns just the inches portion of the Distance
   */
double Distance::getInches() const{
    return _inches;
}

/* Returns the entire distance as the equivalent amount of inches.
        (e.g., 4 feet 3.5 inches would be returned as 51.5 inches)
   */
double Distance::distanceInInches() const{
    return (_feet * 12) + _inches;
}

/* Returns the entire distance as the equivalent amount of feet.
    (e.g., 3 feet 6 inches would be returned as 3.5 feet)
*/
double Distance::distanceInFeet() const{
    return (_feet) + (_inches /12);
}

/* Returns the entire distance as the equivalent amount of meters.
        1 inch equals 0.0254 meters.
        (e.g., 2 feet 8.12 inches would be returned as 0.815848 meters)
   */
double Distance::distanceInMeters() const{
    return (_feet * 0.3048) + (_inches * 0.0254);
}

/* Returns the sum of 2 Distances.
*/
Distance Distance::operator+(const Distance &rhs) const{
    return (Distance(this->_feet + rhs._feet, this->_inches + rhs._inches));
}

/* Returns the difference between 2 Distances.
*/
Distance Distance::operator-(const Distance &rhs) const{
    Distance difference;

    double distanceLHS = this->distanceInInches();
    double distanceRHS = rhs.distanceInInches();
    double totalDistanceInches = distanceLHS - distanceRHS;

    return Distance(totalDistanceInches);

}


/* Outputs to the stream out the Distance in the format: 
    feet' inches'' (i.e. 3' 3.41'')
*/
 ostream & operator<<(ostream &out, const Distance &rhs){
    out << rhs._feet << "' " << rhs._inches << "\"";
    return out;
}



/*  Used by the 2 parameterized constructors to convert any negative values to positive and
    inches >= 12 to the appropriate number of feet and inches.
*/
void Distance::init(){
    if(_feet < 0){
        _feet = _feet * -1;
    }
    if(_inches < 0){
        _inches = _inches * -1;
    }
    // inches >= 12
    // _feet = _feet + inches / 12
    // THIS CONVERSATION RATE MAY BE WRONG ---------------------------------------
    // inches = 19.34
    if(_inches >= 12){
        int feet = _inches/12;
        _feet += _inches / 12;
        _inches = (_inches - (12 * feet));
    }
}
#include "PdbAtom.h"
#include <iostream>
#include <string>
#include <vector>
using namespace std;

PdbAtom::PdbAtom(const vector<double> &coords, const string &atomName,
                 const string &element, double occupancy, double Bfactor,
                 char altLoc)
    : atom(vector<double>(coords), string(element)), pdbAtomName(atomName),
      occupancy(occupancy), Bfactor(Bfactor), altLoc(altLoc) {}

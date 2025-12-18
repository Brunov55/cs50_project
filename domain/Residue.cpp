#include "Residue.h"
#include <map>

void Residue::FindBackboneAtoms() {
    for (PdbAtom &atom : atoms) {
        if (atom.getPdbAtomName() == "N") {
            mBBNitrogen = &atom;
        } else if (atom.getPdbAtomName() == "CA") {
            mBBAlphaCarbon = &atom;
        } else if (atom.getPdbAtomName() == "C") {
            mBBCarbon = &atom;
        } else if (atom.getPdbAtomName() == "O") {
            mBBOxygen = &atom;
        }
    }
}

char Residue::getOneLetterCode() const {
    static const std::map<std::string, char> aaMap = {{"ALA", 'A'},
                                                      {"ARG", 'R'},
                                                      {"ASN", 'N'},
                                                      {"ASP", 'D'},
                                                      {"CYS", 'C'},
                                                      {"GLN", 'Q'},
                                                      {"GLU", 'E'},
                                                      {"GLY", 'G'},
                                                      {"HIS", 'H'},
                                                      {"ILE", 'I'},
                                                      {"LEU", 'L'},
                                                      {"LYS", 'K'},
                                                      {"MET", 'M'},
                                                      {"PHE", 'F'},
                                                      {"PRO", 'P'},
                                                      {"SER", 'S'},
                                                      {"THR", 'T'},
                                                      {"TRP", 'W'},
                                                      {"TYR", 'Y'},
                                                      {"VAL", 'V'},
                                                      // Special cases.
                                                      {"SEC", 'U'},
                                                      {"PYL", 'O'},
                                                      {"ASX", 'B'},
                                                      {"GLX", 'Z'}};

    auto it = aaMap.find(resName);
    if (it != aaMap.end()) {
        return it->second;
    }
    return 'X'; // Unknown
}
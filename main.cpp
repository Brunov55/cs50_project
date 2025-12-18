#include "io/PdbReader.h"
#include <iostream>
#include <memory>
#include <string>
#include <fstream>
#include <iomanip>

void printStructure(const Protein &protein, std::ostream &out) {
    out << "Protein: " << protein.getName() << std::endl;
    for (const Chain &chain : protein.getChains()) {
        out << "  Chain: " << chain.getId() << std::endl;
        for (const Residue &residue : chain.getResidues()) {
            out << "    Residue: " << residue.getResName() 
                << " " << residue.getResSeq() << residue.getiCode() << std::endl;
            for (const PdbAtom &atom : residue.getAtoms()) {
                const auto& coords = atom.getCoordinates();
                out << "      Atom: " << std::setw(4) << std::left << atom.getPdbAtomName()
                    << " Elem: " << std::setw(2) << atom.getElement()
                    << " X: " << std::fixed << std::setprecision(3) << std::setw(8) << coords[0]
                    << " Y: " << std::setw(8) << coords[1]
                    << " Z: " << std::setw(8) << coords[2]
                    << " Occ: " << std::setprecision(2) << atom.getOccupancy()
                    << " B: " << atom.getBfactor()
                    << std::endl;
            }
        }
    }
}

int main(int argc, char *argv[]) {
    std::string in_path;
    std::string out_path;

    for (int i = 1; i < argc; ++i) {
        std::string arg = argv[i];
        if (arg == "--in" && i + 1 < argc) {
            in_path = argv[++i];
        } else if (arg == "--out" && i + 1 < argc) {
            out_path = argv[++i];
        } else if (in_path.empty() && arg.find("--") != 0) {
            in_path = arg;
        }
    }

    if (in_path.empty()) {
        std::cerr << "Usage: ./pdb_parser --in <input.pdb> [--out <output.txt>]" << std::endl;
        return EXIT_FAILURE;
    }

    PDBReader reader;

    try {
        std::unique_ptr<Protein> protein = reader.ReadStructure(in_path);
        if (!protein) {
            std::cerr << "Failed to read structure from " << in_path << std::endl;
            return EXIT_FAILURE;
        }

        if (!out_path.empty()) {
            std::ofstream outputFile(out_path);
            if (outputFile.is_open()) {
                printStructure(*protein, outputFile);
                std::cout << "Output written to " << out_path << std::endl;
            } else {
                std::cerr << "Error: could not open output file " << out_path << std::endl;
                return EXIT_FAILURE;
            }
        } else {
            printStructure(*protein, std::cout);
        }

    } catch (const std::exception &e) {
        std::cerr << "An error occurred: " << e.what() << std::endl;
        return EXIT_FAILURE;
    }

    return EXIT_SUCCESS;
}

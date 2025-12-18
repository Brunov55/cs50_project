#include "PdbReader.h"
#include "../domain/Chain.h"
#include "../domain/PdbAtom.h"
#include "../domain/Protein.h"
#include "../domain/Residue.h"
#include <algorithm>
#include <cctype>
#include <fstream>
#include <iostream>
#include <map>
#include <memory>
#include <string>
#include <vector>

void PDBReader::addOrReplaceAtom(ResidueData &residueData,
                                 const PdbAtom &atom) {
    const std::string pdbName = atom.getPdbAtomName();
    const double occupancy = atom.getOccupancy();
    const char altLoc = atom.getAltLoc();

    bool sameAtomFound = false;
    for (PdbAtom &parsedAtom : residueData.atoms) {
        if (pdbName == parsedAtom.getPdbAtomName()) {
            sameAtomFound = true;
            const double parsedAtomOccupancy = parsedAtom.getOccupancy();
            const char parsedAtomAltLoc = parsedAtom.getAltLoc();

            if (parsedAtomOccupancy < occupancy) {
                parsedAtom = atom;
                break;
            } else if (occupancy == parsedAtomOccupancy && altLoc == 'A' &&
                       parsedAtomAltLoc != 'A') {
                parsedAtom = atom;
                break;
            } else {
                break;
            }
        }
    }

    if (!sameAtomFound) {
        residueData.atoms.push_back(atom);
    }
}

void PDBReader::processAtomLine(
    const std::string &line, std::map<int, ResidueData> &currentChainResidues) {
    const PdbAtom atom = buildAtomFromPDB(line);
    ResidueInfo residueInfo = getResidueInfoFromPDB(line);

    ResidueData &residueData = currentChainResidues[residueInfo.resSeq];
    if (residueData.resName.empty()) {
        residueData.resName = residueInfo.resName;
        residueData.iCode = residueInfo.iCode;
    }

    if (atom.getOccupancy() == 0.00) {
        return;
    }

    addOrReplaceAtom(residueData, atom);
}

PdbAtom PDBReader::buildAtomFromPDB(const std::string &line) {
    std::vector<double> coords(3);
    coords[0] = std::stod(line.substr(30, 8));
    coords[1] = std::stod(line.substr(38, 8));
    coords[2] = std::stod(line.substr(46, 8));

    std::string pdbName = line.substr(12, 4);
    pdbName.erase(0, pdbName.find_first_not_of(" "));
    pdbName.erase(pdbName.find_last_not_of(" ") + 1);
    std::transform(pdbName.begin(), pdbName.end(), pdbName.begin(),
                   [](unsigned char c) { return ::toupper(c); });

    std::string element = line.substr(76, 2);
    element.erase(0, element.find_first_not_of(" "));
    element.erase(element.find_last_not_of(" ") + 1);

    double occupancy = std::stod(line.substr(54, 6));
    double bFactor = std::stod(line.substr(60, 6));
    char altLoc = line[16];

    return PdbAtom(coords, pdbName, element, occupancy, bFactor, altLoc);
}

ResidueInfo PDBReader::getResidueInfoFromPDB(const std::string &line) {
    char chainId = line[21];
    int resSeq = std::stoi(line.substr(22, 4));
    std::string resName = line.substr(17, 3);
    char iCode = line[26];
    return ResidueInfo{chainId, resSeq, resName, iCode};
}

void PDBReader::buildAndStoreChain(
    std::vector<Chain> &chains, char chainId,
    const std::map<int, ResidueData> &residueDataMap) {
    if (residueDataMap.empty()) {
        return;
    }

    std::vector<Residue> residues;
    for (auto const &[resSeq, resData] : residueDataMap) {
        Residue::Key residueKey{resSeq, resData.iCode, chainId};
        residues.emplace_back(resData.resName, residueKey, resData.atoms);
    }
    chains.emplace_back(chainId, std::move(residues));
}

std::unique_ptr<Protein> PDBReader::ReadStructure(const std::string &filePath) {
    std::vector<Chain> chains;
    std::map<int, ResidueData> currentChainResidues;
    char currentChainId = '\0';

    std::ifstream pdbFile(filePath);
    std::string line;

    if (!pdbFile.is_open()) {
        std::cerr << "Error: file could not be opened" << std::endl;
        return nullptr;
    }

    while (std::getline(pdbFile, line)) {
        if (line.substr(0, 4) == "ATOM") {
            char chainId = line[21];
            if (currentChainId == '\0') {
                currentChainId = chainId;
            } else if (chainId != currentChainId) {
                buildAndStoreChain(chains, currentChainId,
                                   currentChainResidues);
                currentChainResidues.clear();
                currentChainId = chainId;
            }
            processAtomLine(line, currentChainResidues);
        } else if (line.substr(0, 3) == "TER") {
            if (currentChainId != '\0') {
                buildAndStoreChain(chains, currentChainId,
                                   currentChainResidues);
                currentChainResidues.clear();
                currentChainId = '\0';
            }
        }
    }
    if (currentChainId != '\0') {
        buildAndStoreChain(chains, currentChainId, currentChainResidues);
    }
    return std::make_unique<Protein>(std::string("new_protein"),
                                     std::move(chains));
}

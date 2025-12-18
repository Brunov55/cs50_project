#ifndef SRC_DOMAIN_RESIDUE_H_
#define SRC_DOMAIN_RESIDUE_H_
#include "../domain/Atom.h"
#include "../domain/PdbAtom.h"
#include <algorithm>
#include <memory>
#include <string>
#include <vector>

class Residue {
  private:
    std::string resName;
    int resSeq;
    char iCode;
    char chainID;
    std::vector<PdbAtom> atoms;
    PdbAtom *mBBNitrogen = nullptr;
    PdbAtom *mBBAlphaCarbon = nullptr;
    PdbAtom *mBBCarbon = nullptr;
    PdbAtom *mBBOxygen = nullptr;

  public:
    struct Key {
        int sequence;
        char insertionCode;
        char chainId;
    };
    explicit Residue(Key key)
        : resSeq(key.sequence), iCode(key.insertionCode), chainID(key.chainId) {
    }
    Residue(std::string resName, Key key, std::vector<PdbAtom> atoms)
        : resName(std::move(resName)), resSeq(key.sequence),
          iCode(key.insertionCode), chainID(key.chainId),
          atoms(std::move(atoms)) {
        FindBackboneAtoms();
    }

    void FindBackboneAtoms();

    [[nodiscard]] const std::string &getResName() const {
        return resName;
    }
    [[nodiscard]] int getResSeq() const { return resSeq; }
    [[nodiscard]] char getiCode() const { return iCode; }
    [[nodiscard]] char getChainID() const { return chainID; }
    [[nodiscard]] std::vector<PdbAtom> &getAtoms() { return atoms; }
    [[nodiscard]] const std::vector<PdbAtom> &getAtoms() const {
        return atoms;
    }
    [[nodiscard]] PdbAtom *getBBNitrogen() const {
        return mBBNitrogen;
    }
    [[nodiscard]] PdbAtom *getBBAlphaCarbon() const {
        return mBBAlphaCarbon;
    }
    [[nodiscard]] PdbAtom *getBBCarbon() const { return mBBCarbon; }
    [[nodiscard]] PdbAtom *getBBOxygen() const { return mBBOxygen; }

    [[nodiscard]] char getOneLetterCode() const;
};

#endif // SRC_DOMAIN_RESIDUE_H_

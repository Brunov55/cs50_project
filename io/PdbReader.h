#ifndef SRC_IO_PDBREADER_H_
#define SRC_IO_PDBREADER_H_
#include "../domain/PdbAtom.h"
#include "../domain/Protein.h"
#include <map>
#include <memory>
#include <string>

struct ResidueData {
    std::string resName;
    char iCode;
    std::vector<PdbAtom> atoms;
};

struct ResidueInfo {
    char chainId;
    int resSeq;
    std::string resName;
    char iCode;
};

class PDBReader {
  private:
    void processAtomLine(const std::string &line,
                         std::map<int, ResidueData> &currentChainResidues);
    void addOrReplaceAtom(ResidueData &residueData, const PdbAtom &atom);
    auto buildAtomFromPDB(const std::string &line) -> PdbAtom;
    auto getResidueInfoFromPDB(const std::string &line) -> ResidueInfo;
    void buildAndStoreChain(std::vector<Chain> &chains, char chainId,
                            const std::map<int, ResidueData> &residueDataMap);

  public:
    auto ReadStructure(const std::string &filePath)
        -> std::unique_ptr<Protein>;
};

#endif // SRC_IO_PDBREADER_H_

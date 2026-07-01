#include <iostream>
#include "CatalogGenerator.h"
#include "Pattern_Generator.h"
#include <filesystem>

int main()
{
    // ***** STEP 1: Generate catalog binary from Hipparcos raw file *****
	std::string hipparcosFile = "../Hipparcos_Catalog_Resources/hip_main.dat";
	double magnitudeLimit = 6.0;    
    std::vector<CatalogStar> hipStars =
        LoadHipparcosCatalog(
            hipparcosFile,
            magnitudeLimit
        );

    std::string binaryFolder = "../Hipparcos_Catalog_Binaries";
    std::string catalogBinaryFile = SaveCatalogBinary(
        hipStars, binaryFolder);

    if (catalogBinaryFile.empty())
    {
        std::cerr << "FATAL: Failed to save catalog binary. Aborting step 2.\n";
        return -1; 
    }

    // ***** STEP 2: Load catalog binary and generate pair database *****
    std::vector<CatalogStar> loadedStars =
        LoadCatalogBinary(
            catalogBinaryFile
        );

    std::vector<StarPairAngle> pairDatabase =
        GeneratePairDatabase(loadedStars);
    std::string pairDatabaseFilePath = "hip_pair_mag6.bin";
    pairDatabaseFilePath = (std::filesystem::path(binaryFolder) / pairDatabaseFilePath).string();
    
    SavePairDatabaseBinary(
        pairDatabase,
        pairDatabaseFilePath
    );

    // ***** Check if Pair Database is Consistent *****
    std::vector<StarPairAngle> loadedPairs =
        LoadPairDatabaseBinary(
            pairDatabaseFilePath
        );
    return 0;
}


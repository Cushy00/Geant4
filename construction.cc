#include "construction.hh"

MyDetectorConstruction::MyDetectorConstruction()
{
    fMessenger = new G4GenericMessenger(this, "/detector/", "Detector Construction");
    DefineMaterials();
}

MyDetectorConstruction::~MyDetectorConstruction()
{}

void MyDetectorConstruction::DefineMaterials()
{
    G4NistManager *nist = G4NistManager::Instance();

    G4double EPSDens = 1.05*g/cm3;
    EPS = nist->BuildMaterialWithNewDensity("EPS100_Scintillator_103","G4_POLYSTYRENE",EPSDens);

    worldMat = nist->FindOrBuildMaterial("G4_AIR");

    G4double energy[7] = {1.239841939*eV/0.2, 1.239841939*eV/0.38, 1.239841939*eV/0.406, 1.239841939*eV/0.42, 
        1.239841939*eV/0.435, 1.239841939*eV/0.450, 1.239841939*eV/0.9};

    G4double rindexWorld[7] = {1.0, 1.0, 1.0, 1.0, 1.0, 1.0, 1.0};

    G4double rindexEPS[7] = {1.65, 1.59, 1.59, 1.585, 1.583, 1.583, 1.58};
    G4double absLenghtEPS[7] = {0.01*cm, 50.0*cm, 50.0*cm, 250*cm, 300*cm, 300*cm, 350*cm};
    G4double spectrumEPS[7] = {0., 0.05, 0.7, 1., 0.8, 0.2, 0.};

    G4MaterialPropertiesTable *mptWorld = new G4MaterialPropertiesTable();
    mptWorld->AddProperty("RINDEX", energy, rindexWorld, 7);

    worldMat->SetMaterialPropertiesTable(mptWorld);


    G4MaterialPropertiesTable *mptEPS = new G4MaterialPropertiesTable();

    mptEPS->AddProperty("RINDEX", energy, rindexEPS, 7);
    mptEPS->AddProperty("FASTCOMPONENT", energy, spectrumEPS, 7);
    mptEPS->AddProperty("ABSLENGHT", energy, absLenghtEPS, 7);

    mptEPS->AddConstProperty("SCINTILLATIONYIELD",8800./MeV);
    mptEPS->AddConstProperty("RESOLUTIONSCALE",1.0);
    mptEPS->AddConstProperty("FASTTIMECONSTANT", 2.4*ns);
    mptEPS->AddConstProperty("YIELDRATIO",1.);
    EPS->SetMaterialPropertiesTable(mptEPS);


    mirrorSurface = new G4OpticalSurface("mirrorSurface");

    mirrorSurface->SetType(dielectric_metal);
    mirrorSurface->SetFinish(ground);
    mirrorSurface->SetModel(unified);

    G4double reflectivity[5] = {0.95, 0.95, 0.95, 0.95, 0.95};

    G4MaterialPropertiesTable *mptMirror = new G4MaterialPropertiesTable();
    mptMirror->AddProperty("REFLECTIVITY", energy, reflectivity, 5);

    mirrorSurface->SetMaterialPropertiesTable(mptMirror);
 
}

G4VPhysicalVolume *MyDetectorConstruction::Construct()
{
    solidWorld = new G4Box("solidWorld", 0.5*m, 0.5*m, 0.5*m);
    logicWorld = new G4LogicalVolume(solidWorld, worldMat, "logicWorld");
    physWorld = new G4PVPlacement(0, G4ThreeVector(0., 0., 0.), logicWorld, "physWorld", 0, false, 0, true);


    solidScintillator = new G4Box("solidScintillator", 6*cm, 6*cm, 0.5*cm);
    logicScintillator = new G4LogicalVolume(solidScintillator, EPS, "logicScintillator");
    physScintillator = new G4PVPlacement(0, G4ThreeVector(0., 0., 0.), logicScintillator, "physScintillator", logicWorld, false, 0, true);

    G4LogicalSkinSurface *skin = new G4LogicalSkinSurface("skin", logicScintillator, mirrorSurface);
    fScoringVolume = logicScintillator;

    solidSipm = new G4Box ("solidSipm", 3*mm, 3*mm, 0.2*mm);
    logicSipm = new G4LogicalVolume(solidSipm, worldMat, "logicSipm");

    G4RotationMatrix* rotation = new G4RotationMatrix();

    rotation->rotateY(90.0*deg);
    physSipm = new G4PVPlacement(rotation, G4ThreeVector(-3.*cm, 6.1*cm, 0), logicSipm, "physSipm", logicWorld, false, 0, true);
    physSipm = new G4PVPlacement(rotation, G4ThreeVector(-3.*cm, -6.1*cm, 0), logicSipm, "physSipm", logicWorld, false, 1, true);
    physSipm = new G4PVPlacement(rotation, G4ThreeVector(3.*cm, 6.1*cm, 0), logicSipm, "physSipm", logicWorld, false, 2, true);
    physSipm = new G4PVPlacement(rotation, G4ThreeVector(3.*cm, -6.1*cm, 0), logicSipm, "physSipm", logicWorld, false, 3, true);

    
    rotation->rotateY(90.0*deg);
    rotation->rotateX(90.0*deg);

    physSipm = new G4PVPlacement(rotation, G4ThreeVector(-6.1*cm, 3*cm, 0), logicSipm, "physSipm", logicWorld, false, 4, true);
    physSipm = new G4PVPlacement(rotation, G4ThreeVector(-6.1*cm, -3*cm, 0), logicSipm, "physSipm", logicWorld, false, 5, true);
    physSipm = new G4PVPlacement(rotation, G4ThreeVector(6.1*cm, 3*cm, 0), logicSipm, "physSipm", logicWorld, false, 6, true);
    physSipm = new G4PVPlacement(rotation, G4ThreeVector(6.1*cm, -3*cm, 0), logicSipm, "physSipm", logicWorld, false, 7, true);

    return physWorld;
}

void MyDetectorConstruction::ConstructSDandField()
{
    MySensitiveDetector *sensDet = new MySensitiveDetector("SensitiveDetector");

    logicSipm->SetSensitiveDetector(sensDet);
    logicScintillator->SetSensitiveDetector(sensDet);
}
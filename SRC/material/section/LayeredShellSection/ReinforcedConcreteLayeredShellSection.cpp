// Code written/implemented by: Maria Jose Nunez
//
// Created: 12/2024
// 
// Description: This file contains the ReinforcedConcreteLayeredShellSection class definition
// A ReinforcedConcreteLayeredShellSection is a subclass of the sectionForceDeformation class and corresponds to the abstract representation
// for the memebrane stress-strain and bending stress-curvature behavior for a optimanzed reinforced concrete layered shell element without
// transverse shear strain in the Finite Element Method Structural Analysis.
//
// Reference:
// 1.
//
// Source: \OpenSees\SRC\material\section\LayeredShellSection
//
// Rev: 1.0

#include <ReinforcedConcreteLayeredShellSection.h>
#include <Vector.h>
#include <Matrix.h>
#include <Channel.h>
#include <FEM_ObjectBroker.h>
#include <elementAPI.h>
#include <Parameter.h>

using namespace std;

// Read input parameters and build the section
void* OPS_ReinforcedConcreteLayeredShellSection()
{
	int numArgs = OPS_GetNumRemainingInputArgs();

	// Parse the script for material parameters
	if (numArgs < 12) {
		opserr << "WARNING insufficient arguments\n";
		opserr << "Want: ReinforcedConcreteLayeredShellSection $tag $nConcLayers $nSteelLayers $thickness -Ccoord {$zb1 $zt1 ... $zbn $ztn} -RScoord {$z1.. $zn} -CmatTag {$CmatTag1 ... $CmatTagn} -RSmatTag {$RSmatTag1 $RSmatTag2}" << endln;
		return 0;
	}

	int tag, nClayers, nSlayers;
	double thickness;
	//double dData[4];				// # of material parameters
	//dData[3] = 0.0;

	int numdata = 1;
	if (OPS_GetIntInput(&numdata, &tag) < 0) {
		opserr << "WARNING invalid section ReinforcedConcreteLayeredShellSection tag" << endln;
		return 0;
	}
	
	if (OPS_GetIntInput(&numdata, &nClayers) < 0) {
		opserr << "WARNING invalid arg $nConcLayers" << endln;
		opserr << "ReinforcedConcreteLayeredShellSection: " << tag << endln;
		return 0;
	}

	if (OPS_GetIntInput(&numdata, &nSlayers) < 0) {
		opserr << "WARNING invalid arg $nSteelLayers" << endln;
		opserr << "ReinforcedConcreteLayeredShellSection: " << tag << endln;
		return 0;
	}

	// PONER ESTE EXTRACTO? CUAL SERIA EN NRO DE CAPAS MINIMO? =====================
	/*if (nLayers < 3) {
		opserr << "ERROR number of layers must be largen than 2" << endln;
		opserr << "ReinforcedConcreteLayeredShellSection: " << tag << endln;
	}*/
	// =============================================================================

	if (OPS_GetDouble(&numdata, &thickness) < 0) {
		opserr << "WARNING invalid arg thickness" << endln;
		opserr << "ReinforcedConcreteLayeredShellSection: " << tag << endln;
		return 0;
	}

	// Se inicializan los vectores
	double nCcoord = 2 * nClayers;
	Vector zbt(nCcoord), z(nSlayers);					// no debiera ser zbt(2*nCLayers) ?????
	for (int i = 0; i < nCcoord; i++) {
		zbt(i) = 0.0;
	}
	z(0) = 0.0; z(1) = 0.0;

	NDMaterial** theConMats;
	NDMaterial** theSteelMats;
	const char* str;
	int* concMatTags, * steelMatTags;
	theConMats = new NDMaterial * [nClayers];
	theSteelMats = new NDMaterial * [nSlayers];
	concMatTags = new int[nClayers];
	steelMatTags = new int[nSlayers];

	numArgs = OPS_GetNumRemainingInputArgs();

	while (numArgs > 0) {
		str = OPS_GetString();
		if (strcmp(str, "-Ccoord") == 0) {
			if (OPS_GetNumRemainingInputArgs() < 2 * nClayers) {
				opserr << "WARNING: insufficient arguments after -Ccoord\n";
				return 0;
			}
			numdata = nCcoord;
			//zbt.resize(nConcLayers);
			if (OPS_GetDoubleInput(&numdata, &zbt(0)) < 0) {
				opserr << "WARNING: invalid concrete layer coordinate value\n";
				return 0;
			}
		}
		else if (strcmp(str, "-RScoord") == 0) {
			if (OPS_GetNumRemainingInputArgs() < nSlayers) {
				opserr << "WARNING: insufficient arguments after -RScoord";
				return 0;
			}
			numdata = nSlayers;
			//z.resize(nRSLayers);
			if (OPS_GetDoubleInput(&numdata, &z(0)) < 0) {
				opserr << "WARNING: invalid reinforced steel layer coordinate value\n";
				return 0;
			}
		}
		else if (strcmp(str, "-CmatTag") == 0) {
			numdata = nClayers;
			if (OPS_GetIntInput(&numdata, concMatTags) < 0) {
				opserr << "Invalid nDMaterial concrete tag for ReinforcedConcreteLayeredShellSection " << tag << endln;
				return 0;
			}
			for (int i = 0; i < nClayers; i++) {
				theConMats[i] = 0;
				theConMats[i] = OPS_getNDMaterial(concMatTags[i]);
				if (theConMats[i] == 0) {
					opserr << "Invalid nDMaterial concrete tag " << concMatTags[i] << " for ReinforcedConcreteLayeredShellSection " << tag << endln;
					return 0;
				}
			}
		}
		else if (strcmp(str, "-RSmatTag") == 0) {
			numdata = nSlayers;
			if (OPS_GetIntInput(&numdata, steelMatTags) < 0) {
				opserr << "Invalid nDMaterial reinforced steel tag for ReinforcedConcreteLayeredShellSection " << tag << endln;
				return 0;
			}
			for (int i = 0; i < nSlayers; i++) {
				theSteelMats[i] = 0;
				theSteelMats[i] = OPS_getNDMaterial(steelMatTags[i]);
				if (theSteelMats[i] == 0) {
					opserr << "Invalid nDMaterial reinforced steel tag " << steelMatTags[i] << " for ReinforcedConcreteLayeredShellSection " << tag << endln;
					return 0;
				}
			}
		}
		else {
			opserr << "WARNING: Invalid option " << str << " in ReinforcedConcreteLayeredShellSection " << tag << endln;
			return 0;
		}

		numArgs = OPS_GetNumRemainingInputArgs();

	}

	SectionForceDeformation* theSection = new ReinforcedConcreteLayeredShellSection(tag, nClayers, nSlayers, thickness, zbt, z, theConMats, theSteelMats);
	// Clean up dynamic memory
	if (theSteelMats != 0)
		delete[] theSteelMats;
	if (theConMats != 0)
		delete[] theConMats;
	if (steelMatTags != 0)
		delete[] steelMatTags;
	if (concMatTags != 0)
		delete[] concMatTags;

	return theSection;
}

//static vector and matrices
ID ReinforcedConcreteLayeredShellSection::array(8);

// Full constructor
ReinforcedConcreteLayeredShellSection::ReinforcedConcreteLayeredShellSection(int tag,		// section tag
	int nConcLayer,																			// number of concrete layers
	int nSteelLayer,																		// number of reinforced steel layers
	double thickness,																		// total thickness
	const Vector coordinatesConcreteLayers,													// coordinates of each concrete layer
	const Vector coordinatesReinforcedSteelLayers,											// coordinates of each reinforced steel layer
	NDMaterial** concrete2DMaterialObjectAtEachLayer,										// array of nDMaterial concrete tags for each layer
	NDMaterial** reinforcedSteel2DMaterialObjectAtEachLayer)								// array of nDMaterial steel tags for each layer		

	:SectionForceDeformation(tag, SEC_TAG_ReinforcedConcreteLayeredShellSection),
	numberConcreteLayers(nConcLayer), numberReinforcedSteelLayers(nSteelLayer), h(thickness), zbt(coordinatesConcreteLayers), z(coordinatesReinforcedSteelLayers),
	CSectionStrain(8), CSectionStress(8), CSectionTangent(8,8),
	TSectionStrain(8), TSectionStress(8), TSectionTangent(8,8), InitialSectionTangent(8,8)
{
	// Set initial values
	for (int i = 0; i < 8; i++) {
		CSectionStrain(i) = 0.0;
		CSectionStress(i) = 0.0;
		TSectionStrain(i) = 0.0;
		TSectionStress(i) = 0.0;
	}

	// Check materials input
	if (concrete2DMaterialObjectAtEachLayer == 0) {
		opserr<< "ReinforcedConcreteLayeredShellSection::ReinforcedConcreteLayeredShellSection() - Null nDMaterial concrete array passed.\n";
		exit(-1);
	}
	if (reinforcedSteel2DMaterialObjectAtEachLayer == 0) {
		opserr<< "ReinforcedConcreteLayeredMembraneSection::ReinforcedConcreteLayeredMembraneSection() - Null nDMaterial reinforced steel array passed.\n";
		exit(-1);
	}

	// Allocate memory for the NDMaterials
	TheReinforcedSteel2DMaterial = new NDMaterial * [numberReinforcedSteelLayers];
	TheConcrete2DMaterial = new NDMaterial * [numberConcreteLayers];

	if (TheReinforcedSteel2DMaterial == 0) {
		opserr << "ReinforcedConcreteLayeredShellSection::ReinforcedConcreteLayeredShellSection() - Failed to allocate pointers for ND reinforced steel materials.\n";
		exit(-1);
	}
	if (TheConcrete2DMaterial == 0) {
		opserr << "ReinforcedConcreteLayeredShellSection::ReinforcedConcreteLayeredShellSection() -  Failed to allocate pointers for ND concrete materials.\n";
		exit(-1);
	}

	// Get copies of the ND reinforced steel materials
	for (int i = 0; i < numberReinforcedSteelLayers; i++) {
		if (reinforcedSteel2DMaterialObjectAtEachLayer[i] == 0) {
			opserr << "ReinforcedConcreteLayeredShellSection::ReinforcedConcreteLayeredShellSection() - Null ND reinforced steel material pointer passed.\n";
			exit(-1);
		}

		TheReinforcedSteel2DMaterial[i] = reinforcedSteel2DMaterialObjectAtEachLayer[i]->getCopy("PlaneStress2D");

		if (TheReinforcedSteel2DMaterial[i] == 0) {
			opserr << "ReinforcedConcreteLayeredShellSection::ReinforcedConcreteLayeredShellSection() - Failed to copy ND reinforced steel material.\n";
			exit(-1);
		}
	}

	// Get copies of the ND concrete materials
	for (int i = 0; i < numberConcreteLayers; i++) {
		if (concrete2DMaterialObjectAtEachLayer[i] == 0) {
			opserr << "ReinforcedConcreteLayeredShellSection::ReinforcedConcreteLayeredShellSection() - Null ND concrete material pointer passed.\n";
			exit(-1);
		}

		TheConcrete2DMaterial[i] = concrete2DMaterialObjectAtEachLayer[i]->getCopy("PlaneStress2D");

		if (TheConcrete2DMaterial[i] == 0) {
			opserr << "ReinforcedConcreteLayeredShellSection::ReinforcedConcreteLayeredShellSection() - Failed to copy ND concrete material.\n";
			exit(-1);
		}
	}

}

// Blank constructor (constructor for blank object that recvSelf needs to be invoked upon) (constructor which should be invoked by an FEM_ObjectBroker only)
ReinforcedConcreteLayeredShellSection::ReinforcedConcreteLayeredShellSection() :
	SectionForceDeformation(0, SEC_TAG_ReinforcedConcreteLayeredShellSection),
	numberConcreteLayers(0), numberReinforcedSteelLayers(0), h(0), zbt(0), z(0),
	CSectionStrain(8), CSectionStress(8), CSectionTangent(8, 8),
	TSectionStrain(8), TSectionStress(8), TSectionTangent(8, 8), InitialSectionTangent(8, 8)
{
	TheConcrete2DMaterial = 0;
	TheReinforcedSteel2DMaterial = 0;

	this->revertToStart();
}

// Destructor (clean up memory the ReinforcedConcreteLayeredShellSection objects allocates)
ReinforcedConcreteLayeredShellSection::~ReinforcedConcreteLayeredShellSection()
{
	if (TheReinforcedSteel2DMaterial != 0) {
		for (int i = 0; i < numberReinforcedSteelLayers; i++)
			if (TheReinforcedSteel2DMaterial[i] != 0)
				delete TheReinforcedSteel2DMaterial[i];
		delete[] TheReinforcedSteel2DMaterial;
	}

	if (TheConcrete2DMaterial != 0) {
		for (int i = 0; i < numberConcreteLayers; i++)
			if (TheConcrete2DMaterial[i] != 0)
				delete TheConcrete2DMaterial[i];
		delete[] TheConcrete2DMaterial;
	}
}

int ReinforcedConcreteLayeredShellSection::setTrialSectionDeformation(const Vector& newTrialSectionStrain)
{
	// Set the strain and curvature in the section at the middle surface 
	this->TSectionStrain = newTrialSectionStrain;

	double membraneStrain[3];
	double bendingCurvature[3];
	for (int i = 0; i < 3; i++) {
		membraneStrain[i] = newTrialSectionStrain[i];
		bendingCurvature[i] = newTrialSectionStrain[i + 3];
	}

	// Get the Section Resultant Stress {N11; N22; N12; M11; M22; M12}
	double sectionResultantStress[6];

	// Get the Shell Section Stiffness: [Dm 0; 0 Db] where Dm = h*[MaterialTangent] is the membrane stiffness Tangent and Db = h^3/12*[MaterialTangent] is the Bending Stiffness Tangent
	double Dm[3][3] = {0};	// Membrane Section Stiffness : [Dm] = h * [MaterialTangent] is the membrane stiffness Tangent = Sum(Tangent_ic(zTop_ic - zBottom_ic)) + Sum(Tangent_is(t_is))
	double Db[3][3] = {0};	// Bending Section Stiffness: [Db] = Sum((1/3)*Tangent_ic*(zTop_ic^3 - zBottom_ic^3)) + Sum(Tangent_is(t_is*z_is^2))
	double Dmb[3][3] = {0};	// Membrane-Bending Section Stiffness: [Dmb] = Sum((1/2)*Tangent_ic*(zTop_ic^2 - zBottom_ic^2)) + Sum(Tangent_is(t_is*z_is))

	// Set the corresponding strain at each concrete layer
	for (int iC = 0; iC < numberConcreteLayers; iC++) {
		// We calculate the trial strain at the concrete layer
		double factor = 0.5 * (zbt(2 * iC) + zbt(2 * iC + 1));
		//newTrialSectionStrainLayer = membraneStrain + factor*bendingCurvature;
		for (int i = 0; i < 3; i++) {
			newTrialSectionStrainLayer(i) = membraneStrain[i] + factor * bendingCurvature[i];
		}
		// Calculate the Principal Direction of Strain
		this->calculateStrainPrincipalDirections01();
		// Set the Trial Strain and Principal Direction (angle, strain) at the concrete layer
		TheConcrete2DMaterial[iC]->setTrialStrain(newTrialSectionStrainLayer);
		const Vector& layerConcreteStress = TheConcrete2DMaterial[iC]->getStress();
		const Matrix& layerConcreteTangent = TheConcrete2DMaterial[iC]->getTangent();
		
		// Add the resultant stress contribution from each concrete layer
		double z_bot = zbt(2 * iC);
		double z_top = zbt(2 * iC + 1);
		double t_layer = z_top - z_bot;
		double z_centroid = 0.5 * (z_bot + z_top);

		for (int i = 0; i < 3; i++) {

			double n_i = t_layer * layerConcreteStress(i);
			double m_i = t_layer * z_centroid * layerConcreteStress(i);

			sectionResultantStress[i] += n_i;
			sectionResultantStress[i + 3] += m_i;
		}
		// Add the Section Stiffness contribution from each concrete layer
		double factorDm  = t_layer;
		double factorDb  = (1.0 / 3.0) * (pow(z_top, 3) - pow(z_bot, 3));
		double factorDmb = 0.5 * (pow(z_top, 2) - pow(z_bot, 2));

		for (int i = 0; i < 3; i++) {
			for (int j = 0; j < 3; j++) {
				Dm[i][j] += factorDm * layerConcreteTangent(i, j);
				Db[i][j] += factorDb * layerConcreteTangent(i, j);
				Dmb[i][j] += factorDmb * layerConcreteTangent(i, j);
			}
		}

	}	// end for iC

	// Set the corresponding strain at each reinforced steel layer
	for (int iRS = 0; iRS < numberReinforcedSteelLayers; iRS++) {
		// Calculate the trial strain at the reinforced steel layer
		for (int i = 0; i < 3; i++) {
			newTrialSectionStrainLayer(i) = membraneStrain[i] + z(iRS) * bendingCurvature[i];
		}
		// Calculate the principal direction of strain
		this->calculateStrainPrincipalDirections01();
		// Set the Trial Strain and  Principal Direction (angle, strain) at the reinforced steel layer
		TheReinforcedSteel2DMaterial[iRS]->setTrialStrain(newTrialSectionStrainLayer);
		const Vector& layerReinforcedSteelStress = TheReinforcedSteel2DMaterial[iRS]->getStress();
		const Matrix& layerReinforcedSteelTangent = TheReinforcedSteel2DMaterial[iRS]->getTangent();

		// Add the resultant stress contribution from each reinforced layer
		for (int i = 0; i < 3; i++) {
			double n_i = layerReinforcedSteelStress(i);		// PREGUNTA: Debiera multiplicarse por el espesor de la capa de acero? Si es que sí, cómo lo calculo?
			double m_i = z(iRS) * layerReinforcedSteelStress(i);

			sectionResultantStress[i] += n_i;
			sectionResultantStress[i + 3] += m_i;
		}
		// Add the section stiffness contribution from each reinforced steel layer 
		for (int i = 0; i < 3; i++) {
			for (int j = 0; j < 3; j++) {
				Dm[i][j]  += layerReinforcedSteelTangent(i, j);
				Db[i][j]  += pow(z(iRS), 2) * layerReinforcedSteelTangent(i, j);
				Dmb[i][j] += z(iRS) * layerReinforcedSteelTangent(i, j);
			}
		}
	}	// end for iRS

	// Set the trial stress and tangent
	TSectionStress.Zero();
	for (int i = 0; i < 6; i++) {
		TSectionStress(i) = sectionResultantStress[i];
	}
	TSectionStress(6) = 1e-8;
	TSectionStress(7) = 1e-8;

	TSectionTangent.Zero();
	for (int i = 0; i < 3; i++) {
		for (int j = 0; j < 3; j++) {
			TSectionTangent(i, j)         = Dm[i][j];	
			TSectionTangent(i, j + 3)     = Dmb[i][j];
			TSectionTangent(i + 3, j)     = Dmb[i][j];		// PREGUNTA: ¿Dmb matriz simetrica? ¿No es necesario trasponer Dmb?
			TSectionTangent(i + 3, j + 3) = Db[i][j];
		}
	}
	TSectionTangent(6, 6) = 1e-8;
	TSectionTangent(7, 7) = 1e-8;

	return 0;
}

const Vector& ReinforcedConcreteLayeredShellSection::getSectionDeformation(void)
{
	return TSectionStrain;
}

const Vector& ReinforcedConcreteLayeredShellSection::getStressResultant(void)
{
	return TSectionStress;
}

const Matrix& ReinforcedConcreteLayeredShellSection::getSectionTangent(void)
{
	return TSectionTangent;
}

const Vector& ReinforcedConcreteLayeredShellSection::getCommittedStrain(void)
{
	return CSectionStrain;
}

const Vector& ReinforcedConcreteLayeredShellSection::getCommittedStress(void)
{
	return CSectionStress;
}

// density per unit area
double ReinforcedConcreteLayeredShellSection::getRho(void)
{
	return 0;
}

const Matrix& ReinforcedConcreteLayeredShellSection::getInitialTangent(void)
{
	// Get the Initial Shell Section Stiffness:[Dm 0 ; 0 Db] where Dm = h*[MaterialTangent] is the membrane stiffness Tangent, and Db = h^3/12*[MaterialTangent] is the Bending Stiffness Tangent
	// Membrane Section Stiffness : [Dm] = h * [MaterialTangent] is the membrane stiffness Tangent = Sum(Tangent_ic(zTop_ic - zBottom_ic)) + Sum(Tangent_is(t_is))
	double Dm[3][3] = { 0 };
	double Db[3][3] = { 0 };
	double Dmb[3][3] = { 0 };

	// Add the section stiffness contribution from each concrete layer
	for (int iC = 0; iC < numberConcreteLayers; iC++) {
		
		const Matrix& layerConcreteInitialTangent = TheConcrete2DMaterial[iC]->getInitialTangent();

		double z_bot = zbt(2 * iC);
		double z_top = zbt(2 * iC + 1);
		double t_layer = z_top - z_bot;

		double factorDm = t_layer;
		double factorDb = (1.0 / 3.0) * (pow(z_top, 3) - pow(z_bot, 3));
		double factorDmb = 0.5 * (pow(z_top, 2) - pow(z_bot, 2));

		for (int i = 0; i < 3; i++) {
			for (int j = 0; j < 3; j++) {
				Dm[i][j] += factorDm * layerConcreteInitialTangent(i, j);
				Db[i][j] += factorDb * layerConcreteInitialTangent(i, j);
				Dmb[i][j] += factorDmb * layerConcreteInitialTangent(i, j);
			}
		}
	} // end for iC

	// Add the section stiffness contribution from each reinforced steel layer
	for (int iRS = 0; iRS < numberReinforcedSteelLayers; iRS++) {

		const Matrix& layerReinforcedSteelInitialTangent = TheReinforcedSteel2DMaterial[iRS]->getInitialTangent();

		for (int i = 0; i < 3; i++) {
			for (int j = 0; j < 3; j++) {
				Dm[i][j] += layerReinforcedSteelInitialTangent(i, j);
				Db[i][j] += pow(z(iRS), 2) * layerReinforcedSteelInitialTangent(i, j);
				Dmb[i][j] += z(iRS) * layerReinforcedSteelInitialTangent(i, j);
			}
		}

	} // end for iRS

	InitialSectionTangent.Zero();
	for (int i = 0; i < 3; i++) {
		for (int j = 0; j < 3; j++) {
			InitialSectionTangent(i, j) = Dm[i][j];
			InitialSectionTangent(i, j + 3) = Dmb[i][j];
			InitialSectionTangent(i + 3, j) = Dmb[i][j];		// PREGUNTA: ¿Dmb matriz simetrica? ¿No es necesario trasponer Dmb?
			InitialSectionTangent(i + 3, j + 3) = Db[i][j];
		}
	}
	InitialSectionTangent(6, 6) = 1e-8;
	InitialSectionTangent(7, 7) = 1e-8;

	return InitialSectionTangent;
}

SectionForceDeformation* ReinforcedConcreteLayeredShellSection::getCopy(void)
{
	ReinforcedConcreteLayeredShellSection* theCopy = new ReinforcedConcreteLayeredShellSection(this->getTag(),
		numberConcreteLayers,
		numberReinforcedSteelLayers,
		h,
		zbt,
		z,
		TheConcrete2DMaterial,
		TheReinforcedSteel2DMaterial);

	return theCopy;
}

const ID& ReinforcedConcreteLayeredShellSection::getType(void)
{
	// ARREGLAR
	static bool initialized = false;
	if (!initialized) {
		array(0) = SECTION_RESPONSE_FXX;
		array(1) = SECTION_RESPONSE_FYY;
		array(2) = SECTION_RESPONSE_FXY;
		array(3) = SECTION_RESPONSE_MXX;
		array(4) = SECTION_RESPONSE_MYY;
		array(5) = SECTION_RESPONSE_MXY;
		array(6) = SECTION_RESPONSE_VXZ;
		array(7) = SECTION_RESPONSE_VYZ;
		initialized = true;
	}
	return array;
	
}

int ReinforcedConcreteLayeredShellSection::getOrder(void) const
{
	return 6;
}

int ReinforcedConcreteLayeredShellSection::commitState(void)
{
	int success = 0;

	// Commit the state for echa concrete layer
	for (int iC = 0; iC < numberConcreteLayers; iC++)
		success += TheConcrete2DMaterial[iC]->commitState();
	
	// Commit the state for each reinforced steel layer
	for (int iRS = 0; iRS < numberReinforcedSteelLayers; iRS++)
		success += TheReinforcedSteel2DMaterial[iRS]->commitState();

	// Commit the history variables
	CSectionStrain = TSectionStrain;
	CSectionStress = TSectionStress;
	CSectionTangent = TSectionTangent;

	return success;
}

int ReinforcedConcreteLayeredShellSection::revertToLastCommit(void)
{
	int success = 0;

	// Revert to last commit the state of each concrete layer
	for (int iC = 0; iC < numberConcreteLayers; iC++)
		success += TheConcrete2DMaterial[iC]->revertToLastCommit();

	// Revert to last commit the state for each reinforced steel layer
	for (int iRS = 0; iRS < numberReinforcedSteelLayers; iRS++)
		success += TheReinforcedSteel2DMaterial[iRS]->revertToLastCommit();

	// Revert the history variables to last commit
	TSectionStrain = CSectionStrain;
	TSectionStress = CSectionStress;
	TSectionTangent = CSectionTangent;

	return success;
}

int ReinforcedConcreteLayeredShellSection::revertToStart(void)
{
	int success = 0;

	// Revert to start the state of each concrete layer
	for (int iC = 0; iC < numberConcreteLayers; iC++)
		success += TheConcrete2DMaterial[iC]->revertToStart();

	// Revert to start the state for each reinforced steel layer
	for (int iRS = 0; iRS < numberReinforcedSteelLayers; iRS++)
		success += TheReinforcedSteel2DMaterial[iRS]->revertToStart();

	// Revert the state variables to start
	//// Committed state variables
	CSectionStrain.Zero();
	CSectionStress.Zero();
	CSectionTangent = this->getInitialTangent();
	//// Trial state variables
	TSectionStrain.Zero();
	TSectionStress.Zero();
	TSectionTangent = CSectionTangent;

	return success;
}

int ReinforcedConcreteLayeredShellSection::sendSelf(int commitTag, Channel& theChannel)
{
	/*
	int res = 0;
	int dataTag = this->getDbTag();

	static Vector data(5);
	data(0) = this->getTag();
	data(1) = E;
	data(2) = nu;
	data(3) = t;
	data(4) = rho;

	res += theChannel.sendVector(dataTag, commitTag, data);
	if (res < 0) {
		opserr << "WARNING ElasticMembraneSection::sendself() - " << this->getTag() << " failed to send Vector\n";
		return res;
	}
	
	return res;
	*/
	return 0;
}

int ReinforcedConcreteLayeredShellSection::recvSelf(int commitTag, Channel& theChannel, FEM_ObjectBroker& theBroker)
{
	/*
	int res = 0;
	int dataTag = this->getDbTag();

	static Vector data(5);

	res += theChannel.recvVector(dataTag, commitTag, data);
	if (res < 0) {
		opserr << "WARNING ElasticMembraneSection::recvSelf() - failed to receive Vector\n";
		return res;
	}

	this->setTag((int)data(0));
	E   = data(1);
	nu  = data(2);
	t   = data(3);
	rho = data(4);

	return res;
	*/
	return 0;
}

void ReinforcedConcreteLayeredShellSection::Print(OPS_Stream& s, int flag)
{
	/*
	s << "ElasticMembraneSection tag: " << this->getTag() << endln;
	s << "Young's Modulus E = " << E << endln;
	s << "Poisson's Ratio v = " << nu << endln;
	s << "Thickness t = " << t << endln;
	s << "Density rho = " << rho << endln;
	*/
}

void ReinforcedConcreteLayeredShellSection::calculateStrainPrincipalDirections01(void) {
	double Tstrain[3];		//ex, ey, gamma
	double doubleThetaPD, cos2Theta, sin2Theta;
	Tstrain[0] = newTrialSectionStrainLayer(0);		// ex
	Tstrain[1] = newTrialSectionStrainLayer(1);		// ey
	Tstrain[2] = newTrialSectionStrainLayer(2);		// gxy

	double averageStrains = 0.5 * (Tstrain[0] + Tstrain[1]);
	double deltaStrains = Tstrain[0] - Tstrain[1];
	double constantCS = pow(pow(deltaStrains, 2) + pow(Tstrain[2], 2), 0.5);
	if (deltaStrains == 0.0 && Tstrain[2] == 0.0) {
		doubleThetaPD = 0.0;
	}
	else {
		cos2Theta = deltaStrains / constantCS;
		sin2Theta = Tstrain[2] / constantCS;
		this->calculateAngle01(cos2Theta, sin2Theta, doubleThetaPD);
	}

	thetaPrincipalDirection = 0.5 * doubleThetaPD;
	strainPrincipalDirection(0) = averageStrains + 0.5 * constantCS;
	strainPrincipalDirection(1) = averageStrains - 0.5 * constantCS;
	strainPrincipalDirection(2) = 0.0;

	return;
}

void ReinforcedConcreteLayeredShellSection::calculateAngle01(double cosTheta, double sinTheta, double& theta) 
{
	double thetaFromCos, thetaFromSin;

	thetaFromCos = acos(cosTheta);
	thetaFromSin = asin(sinTheta);

	if (thetaFromCos <= pi / 2.0 + 1e-7) {
		theta = thetaFromSin;
	}
	else {
		if (thetaFromSin >= 0.0) {
			theta = thetaFromCos;
		}
		else {
			theta = -thetaFromCos;
		}
	}

	return;
}
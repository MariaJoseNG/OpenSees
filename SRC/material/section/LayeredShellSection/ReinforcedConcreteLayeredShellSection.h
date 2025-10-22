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

#ifndef ReinforcedConcreteLayeredShellSection_h
#define ReinforcedConcreteLayeredShellSection_h

#include <stdio.h>
#include <stdlib.h>
#include <math.h>

#include <Vector.h>
#include <Matrix.h>
#include <ID.h>
#include <NDMaterial.h>

#include <SectionForceDeformation.h>

class ReinforcedConcreteLayeredShellSection : public SectionForceDeformation {
public:

	ReinforcedConcreteLayeredShellSection(int tag,					// section tag
		int nConcLayer,												// number of concrete layers
		int nSteelLayer,											// number of reinforced steel layers
		double thickness,											// total thickness
		//double* coordinatesConcreteLayers,						// coordinates of each concrete layer
		//double* coordinatesReinforcedSteelLayers,					// coordinates of each reinforced steel layer
		const Vector zbt,											// coordinates of each concrete layer
		const Vector z,												// coordinates of each reinforced steel layer
		NDMaterial** concrete2DMaterialObjectAtEachLayer,			// array of nDMaterial concrete tags for each layer
		NDMaterial** reinforcedSteel2DMaterialObjectAtEachLayer);	// array of nDMaterial steel tags for each layer
	    //double rho = 0.0);										// mass density	(mass per unit 3D volume)									

	ReinforcedConcreteLayeredShellSection();

	~ReinforcedConcreteLayeredShellSection();

	int setTrialSectionDeformation(const Vector& newTrialSectionStrain);

	// Public methods to obtain strain, stress, tangent and residual information
	const Vector& getSectionDeformation(void);
	const Vector& getStressResultant(void);
	const Matrix& getSectionTangent(void);
	const Matrix& getInitialTangent(void);

	// Public methods to obtain a copy of section and other information
	SectionForceDeformation* getCopy(void);
	const char* getClassType(void) const { return "ReinforcedConcreteLayeredShellSection"; };
	const ID& getType(void);
	int getOrder(void) const;
	
	// Public methods to set the state of the section
	int commitState(void);
	int revertToLastCommit(void);
	int revertToStart(void);

	// Public methods for output
	int sendSelf(int commitTag, Channel& theChannel);
	int recvSelf(int commitTag, Channel& theChannel, FEM_ObjectBroker& theBroker);

	void Print(OPS_Stream& s, int flag);

	// Functions used for recorders
	const Vector& getCommittedStrain(void);
	const Vector& getCommittedStress(void);

	// Density per unit area
	double getRho(void);															

private:								

	void calculateStrainPrincipalDirections01(void);								// Calculate the principal directions for the strains (11, 22, 12) using the calculateAngle01 method
	void calculateAngle01(double cosTheta, double sinTheta, double& theta);			// Calculate the theta angle [-pi,pi] from the cos(theta) and sin(theta)

	// Private attributes
	int numberConcreteLayers;														// Store the number of Concrete layers
	int numberReinforcedSteelLayers;												// Store the number of Reinforced Steel Layer
	double h;																		// Store the total thickness of the section 
	Vector zbt;																		// coordinates of each concrete layer		
	Vector z;																		// coordinates of each reinforced steel layer
	NDMaterial** TheConcrete2DMaterial;												// Array of ND concrete materials
	NDMaterial** TheReinforcedSteel2DMaterial;										// Array of ND reinforced steel materials

	double thetaPrincipalDirection;													// Store the orientation of the Principal Diorection in the material
	Vector strainPrincipalDirection;												// Store the principal strains
	//const double pi;

	//static ID array;

	// Committed State Variables
	Vector CSectionStrain;							// Store the commit strains of the shell section
	Vector CSectionStress;							// Store the commit stress of the shell section
	Matrix CSectionTangent;							// Store the commit tangent of the shell section
	// Trial State Variables
	Vector newTrialSectionStrainLayer;				// Store the strain vector ???????????????
	Vector TSectionStrain;							// Store the trial strains of the shell section
	Vector TSectionStress;							// Store the trial stress of the shell section
	Matrix TSectionTangent;							// Store the trial tangent of the shell section
	Matrix InitialSectionTangent;					// Store the initial tangent of the shell section


	// Calulated section parameters
	//const double pi;
	static constexpr double pi = 3.1415926535;

	static ID array;
};

#endif // !ReinforcedConcreteLayeredShellSection_h

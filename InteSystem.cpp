#include <iostream>
#include <vector>
#include <map>
#include <queue>
#include <string>



const int SLOTS_PER_RULE = 4;

//Data structure

struct Rule {
    std::vector<std::string> ifClauses;  //Conditions
    std::string thenClauses;   //Condition
};

struct TreatmentRule {
    std::vector<std::string> ifClauses;
    std::string thenTreatment;
};

//Global map to store the true/false answers for the sysmptoms.
std::map<std::string, bool> variableList;  //For backward chaining
std::map<std::string, bool> treatmentFacts;  //For forward chaining

//Global rule bases
std::vector<Rule> diagnosisRules;
std::vector<TreatmentRule> treatmentRule;

//BackWard chaining
std::vector<std::string> bc_clauseList; //List of condition variables
std::vector<std::string> bc_ruleConclusions; //Rule's conclusion for the diagnosis
//Forward chaining
std::vector<std::string> fc_clauseList;  //List for treatment rule conditions
std::vector<std::string> fc_ruleTreatment;  //Rule's treatment recommendation


// ***** Utility Functions
// A yes/no question function
bool askQuestion(const std::string &question);

//This function returns the value for a given symptom to be placed
//In the backward chaining. If not known, then the function asks the user.
bool getSymptom(const std::string &symptom);

//Get the treatment facts
bool getTreatmentFact(const std::string &fact);
//BackWard chaining functions

//Set the clause variable list and conclusion list for the diagnosis.
void setupBackwardChaining() {
    bc_clauseList.clear();
    bc_ruleConclusions.clear();
    for (const Rule &r : diagnosisRules) {
        for (int i = 0; i < SLOTS_PER_RULE; i++) {
            if (i < r.ifClauses.size())
                bc_clauseList.push_back(r.ifClauses[i]);
            else
                bc_clauseList.push_back(""); // pads if fewer than 4 conditions
        }
        bc_ruleConclusions.push_back(r.thenClauses);
    }
}

std::string generateQuestion(const std::string &symptom) {
    if (symptom == "Female" || symptom == "Male")
    return "Are you " + symptom + "?";
    else
    return "Do you have " + symptom + "?";
}


//Iterates over all rules, for each rule it ensures that every condition is instantiated
// and ask the user if needed. Then it checks the conditions and returns the rule's condition.
std::string process_backward();

//Sets the lists and then processes the diagnosis.
std::string bc_main();

//Setting up the variable list and treatment list
void setupForwardChaining();

//Forward chaining process function
//Like the backward chaining, this function iterates over each treatment rule,
// for the rule we check if need more info from the user if true then we return the treatment.
std::string process_forward();

//It asserts if the diagnosis fact is true then it continues with the forward process.
std::string fc_main(const std::string &diagnosis);


// The initialization of the rules
// *******************************

void initializeRules() {
    
        diagnosisRules = {
            {{"Female", "LumpInBreast", "ChangeInBreastSize", "SwollenNipples"}, "Breast Cancer"},
            {{"Female", "AbnormalMammogram", "LumpInBreast"}, "Breast Cancer"},
            {{"Female", "PelvicPain", "VaginalBleeding", "OvarianMass"}, "Ovarian Cancer"},
            {{"Female", "AbdominalBloating", "PelvicPain", "DifficultyEating"}, "Ovarian Cancer"},
            {{"Female", "VaginalBleeding", "PelvicPain", "WeightLoss"}, "Cervical Cancer"},
            {{"Female", "IrregularMenstruation", "VaginalBleeding", "PelvicPain"}, "Cervical Cancer"},
            {{"Male", "DifficultyUrination", "FrequentUrination", "BackPain"}, "Prostate Cancer"},
            {{"Male", "TesticularLump", "ScrotalSwelling", ""}, "Testicular Cancer"},
            {{"ChronicCough", "Hemoptysis", "ChestPain", ""}, "Lung Cancer"},
            {{"ChronicCough", "ShortnessOfBreath", "WeightLoss", ""}, "Lung Cancer"},
            {{"AbnormalBleeding", "BloodInStool", "AbdominalPain", "WeightLoss"}, "Colorectal Cancer"},
            {{"AbdominalPain", "Jaundice", "WeightLoss", "DifficultyEating"}, "Pancreatic Cancer"},
            {{"AbdominalPain", "Diabetes", "WeightLoss", ""}, "Pancreatic Cancer"},
            {{"Jaundice", "DarkUrine", "LiverMass", "WeightLoss"}, "Liver Cancer"},
            {{"SkinLesion", "ChangingMole", "Itching", ""}, "Melanoma"},
            {{"SkinLesion", "Itching", "", ""}, "Non-Melanoma Skin Cancer"},
            {{"UnexplainedFever", "SwollenLymphNodes", "NightSweats", "WeightLoss"}, "Lymphoma"},
            {{"PersistentFatigue", "BonePain", "FrequentInfections", "UnexplainedBleeding"}, "Leukemia"},
            {{"Dysphagia", "WeightLoss", "ChestPain", ""}, "Esophageal Cancer"},
            {{"AbdominalPain", "Nausea", "Vomiting", "WeightLoss"}, "Stomach Cancer"},
            {{"Headache", "Nausea", "Vomiting", "NeurologicalDeficits"}, "Brain Cancer"},
            {{"BloodInUrine", "FrequentUrination", "PainDuringUrination", ""}, "Bladder Cancer"},
            {{"BloodInUrine", "AbdominalPain", "PersistentFatigue", "WeightLoss"}, "Kidney Cancer"},
            {{"MouthUlcer", "PersistentSoreThroat", "DifficultySwallowing", ""}, "Oral Cancer"},
            {{"NeckMass", "Hoarseness", "DifficultySwallowing", ""}, "Thyroid Cancer"},
            {{"PersistentSoreThroat", "EarPain", "DifficultySwallowing", ""}, "Oropharyngeal Cancer"},
            {{"GenitalLesion", "PersistentItchingArea", "VaginalBleeding", ""}, "Anogenital Cancer"},
            {{"SwollenLymphNodes", "NightSweats", "UnexplainedFever", "Itching"}, "Hodgkin's Lymphoma"},
            {{"SwollenLymphNodes", "UnexplainedFever", "WeightLoss", "PersistentFatigue"}, "Non-Hodgkin's Lymphoma"},
            {{"BonePain", "SwollenLymphNodes", "UnexplainedFever", ""}, "Bone Cancer"},
            {{"AbnormalLump", "Pain", "RapidGrowth", ""}, "Sarcoma"}
        };
        treatmentRule = {
            // Breast Cancer treatment rules:
            {{"Diagnosis:Breast Cancer", "BiopsyConfirmed", "Malignant", ""}, "Treatment: Surgery, Radiation, and Chemotherapy"},
            {{"Diagnosis:Breast Cancer", "BiopsyConfirmed", "NonMalignant", ""}, "Treatment: Lumpectomy and Radiation"},
    
            // Prostate Cancer treatment rules:
            {{"Diagnosis:Prostate Cancer", "PSAHigh", "BiopsyConfirmed", ""}, "Treatment: Radical Prostatectomy and Hormone Therapy"},
            {{"Diagnosis:Prostate Cancer", "PSANormal", "BiopsyConfirmed", ""}, "Treatment: Active Surveillance and Radiation Therapy"},
    
            // Lung Cancer treatment rules:
            {{"Diagnosis:Lung Cancer", "SmallCell", "AdvancedStage", ""}, "Treatment: Chemotherapy and Radiation"},
            {{"Diagnosis:Lung Cancer", "NonSmallCell", "EarlyStage", ""}, "Treatment: Surgical Resection"},
    
            // Colorectal Cancer treatment rules:
            {{"Diagnosis:Colorectal Cancer", "Resectable", "", ""}, "Treatment: Surgical Resection followed by Chemotherapy"},
            {{"Diagnosis:Colorectal Cancer", "NonResectable", "", ""}, "Treatment: Chemotherapy and Radiation Therapy"},
    
            // Ovarian Cancer treatment rules:
            {{"Diagnosis:Ovarian Cancer", "SurgicalCandidate", "", ""}, "Treatment: Debulking Surgery followed by Chemotherapy"},
            {{"Diagnosis:Ovarian Cancer", "NonSurgicalCandidate", "", ""}, "Treatment: Chemotherapy and Palliative Care"},
    
            // Cervical Cancer treatment rules:
            {{"Diagnosis:Cervical Cancer", "EarlyStage", "", ""}, "Treatment: Radical Hysterectomy"},
            {{"Diagnosis:Cervical Cancer", "AdvancedStage", "", ""}, "Treatment: Radiation Therapy and Chemotherapy"},
    
            // Testicular Cancer treatment rules:
            {{"Diagnosis:Testicular Cancer", "StageI", "", ""}, "Treatment: Orchiectomy and Surveillance"},
            {{"Diagnosis:Testicular Cancer", "StageII", "", ""}, "Treatment: Orchiectomy followed by Chemotherapy"},
    
            // Pancreatic Cancer treatment rules:
            {{"Diagnosis:Pancreatic Cancer", "Resectable", "", ""}, "Treatment: Whipple Procedure followed by Chemotherapy"},
            {{"Diagnosis:Pancreatic Cancer", "NonResectable", "", ""}, "Treatment: Chemotherapy and Palliative Care"},
    
            // Liver Cancer treatment rules:
            {{"Diagnosis:Liver Cancer", "EarlyStage", "", ""}, "Treatment: Surgical Resection or Liver Transplant"},
            {{"Diagnosis:Liver Cancer", "AdvancedStage", "", ""}, "Treatment: Ablation Therapy and Chemotherapy"},
    
            // Melanoma treatment rules:
            {{"Diagnosis:Melanoma", "ThinTumor", "", ""}, "Treatment: Surgical Excision"},
            {{"Diagnosis:Melanoma", "ThickTumor", "", ""}, "Treatment: Excision with Sentinel Lymph Node Biopsy and Immunotherapy"},
    
            // Non-Melanoma Skin Cancer treatment:
            {{"Diagnosis:Non-Melanoma Skin Cancer", "", "", ""}, "Treatment: Mohs Surgery or Topical Chemotherapy"},
    
            // Lymphoma treatment rules:
            {{"Diagnosis:Hodgkin's Lymphoma", "", "", ""}, "Treatment: ABVD Chemotherapy and Radiation Therapy"},
            {{"Diagnosis:Non-Hodgkin's Lymphoma", "", "", ""}, "Treatment: CHOP or R-CHOP Chemotherapy"},
    
            // Leukemia treatment rules:
            {{"Diagnosis:Leukemia", "Acute", "", ""}, "Treatment: Intensive Chemotherapy and Bone Marrow Transplant"},
            {{"Diagnosis:Leukemia", "Chronic", "", ""}, "Treatment: Targeted Therapy and Monitoring"},
    
            // Esophageal Cancer treatment rules:
            {{"Diagnosis:Esophageal Cancer", "Resectable", "", ""}, "Treatment: Esophagectomy followed by Chemoradiotherapy"},
            {{"Diagnosis:Esophageal Cancer", "NonResectable", "", ""}, "Treatment: Chemoradiotherapy"},
    
            // Stomach Cancer treatment rules:
            {{"Diagnosis:Stomach Cancer", "Operable", "", ""}, "Treatment: Gastrectomy followed by Chemotherapy"},
            {{"Diagnosis:Stomach Cancer", "Inoperable", "", ""}, "Treatment: Chemotherapy and Palliative Care"},
    
            // Brain Cancer treatment rules:
            {{"Diagnosis:Brain Cancer", "Operable", "", ""}, "Treatment: Surgical Resection followed by Radiation and Chemotherapy"},
            {{"Diagnosis:Brain Cancer", "Inoperable", "", ""}, "Treatment: Radiation and Chemotherapy"},
    
            // Bladder Cancer treatment rules:
            {{"Diagnosis:Bladder Cancer", "EarlyStage", "", ""}, "Treatment: Transurethral Resection and Intravesical Therapy"},
            {{"Diagnosis:Bladder Cancer", "AdvancedStage", "", ""}, "Treatment: Radical Cystectomy and Chemotherapy"},
    
            // Kidney Cancer treatment rules:
            {{"Diagnosis:Kidney Cancer", "Localized", "", ""}, "Treatment: Partial or Radical Nephrectomy"},
            {{"Diagnosis:Kidney Cancer", "Metastatic", "", ""}, "Treatment: Targeted Therapy and Immunotherapy"},
    
            // Oral Cancer treatment rules:
            {{"Diagnosis:Oral Cancer", "EarlyStage", "", ""}, "Treatment: Surgical Excision"},
            {{"Diagnosis:Oral Cancer", "AdvancedStage", "", ""}, "Treatment: Surgical Excision followed by Radiotherapy"},
    
            // Thyroid Cancer treatment rules:
            {{"Diagnosis:Thyroid Cancer", "", "", ""}, "Treatment: Thyroidectomy followed by Radioactive Iodine Therapy"},
    
            // Oropharyngeal Cancer treatment rules:
            {{"Diagnosis:Oropharyngeal Cancer", "", "", ""}, "Treatment: Surgical Resection and Radiation Therapy"},
    
            // Anogenital Cancer treatment rules:
            {{"Diagnosis:Anogenital Cancer", "", "", ""}, "Treatment: Surgical Excision and Radiation Therapy"},
    
            // Bone Cancer treatment rules:
            {{"Diagnosis:Bone Cancer", "Operable", "", ""}, "Treatment: Limb Salvage Surgery and Chemotherapy"},
            {{"Diagnosis:Bone Cancer", "Inoperable", "", ""}, "Treatment: Chemotherapy and Palliative Care"},
    
            // Sarcoma treatment rules:
            {{"Diagnosis:Sarcoma", "Resectable", "", ""}, "Treatment: Surgical Resection followed by Chemotherapy and Radiation"},
            {{"Diagnosis:Sarcoma", "NonResectable", "", ""}, "Treatment: Chemotherapy and Radiation"}
        };
        }

// Main Function



int main() {
std::cout << "\n--- Cancer Diagnosis Expert System ---\n" << std::endl;

initializeRules();

//BackWard chaining for diagnosis

std::string diagnosis = bc_main();
std::cout << "\nDiagnosis : " << diagnosis << std::endl;

//Forward chaining for treatment recommendation

std::string treatmentRec = fc_main(diagnosis);
std::cout << "\nTreatment Recomendation: " << treatmentRec << std::endl;

    return 0;
}

//Prototypes definitions.


bool askQuestion(const std::string &question) {
    std::string answer;
    std::cout << question << " (yes/no): ";
    std::cin >> answer;
    return (answer == "yes" || answer == "y");
}

bool getSymptom(const std::string &symptom) {
    if (variableList.find(symptom) != variableList.end())
        return variableList[symptom];
    bool response = askQuestion(generateQuestion(symptom));
    variableList[symptom] = response;
    return response;
}


bool getTreatmentFact(const std::string &fact) {
    if (treatmentFacts.find(fact) != treatmentFacts.end())
        return treatmentFacts[fact];
    bool response = askQuestion(std::string("Please answer about ") + fact + " ");
    treatmentFacts[fact] = response;
    return response;
}


//BackWard chaining function prototypes definition.


std::string process_backward() {
    int numRules = bc_ruleConclusions.size();
    for (int i = 0; i < numRules; i++) {
        bool ruleSatisfied = true;
        for (int j = 0; j < SLOTS_PER_RULE; j++) {
            std::string var = bc_clauseList[i * SLOTS_PER_RULE + j];
            if (var == "") continue;  //If the slot is empty then continue
            //If the variable is not known ask the user.
            if (variableList.find(var) == variableList.end())
            variableList[var] = askQuestion(generateQuestion(var));
            //If the condition is false, then the rule doesn't proceed.
            if (!variableList[var]) {
                ruleSatisfied = false;
                break;
            }
        }
        if (ruleSatisfied)
        return bc_ruleConclusions[i];
    }
    return "Unknown Cancer";
}


std::string bc_main() {
    setupBackwardChaining();


std::string diagnosis = process_backward();
return diagnosis;
}


// ** Forward chaining prototypes definition.

void setupForwardChaining() {
fc_clauseList.clear();  //Clean the list first.
fc_ruleTreatment.clear();  //Clean it too.

for (const TreatmentRule &tr : treatmentRule) {
for (int i = 0; i < SLOTS_PER_RULE; i++) {
    if (i < tr.ifClauses.size())
    fc_clauseList.push_back(tr.ifClauses[i]);
    else
    fc_clauseList.push_back("");
}
fc_ruleTreatment.push_back(tr.thenTreatment);   
}
}


std::string process_forward() {
    int numRules = fc_ruleTreatment.size();
    for (int i = 0; i < numRules; i++) {
        bool ruleSatisfied = true;
        for (int j = 0; j < SLOTS_PER_RULE; j++) {
            std::string fact = fc_clauseList[i * SLOTS_PER_RULE + j];
            if (fact == "") continue;
            if (treatmentFacts.find(fact) == treatmentFacts.end())
            treatmentFacts[fact] = askQuestion(std::string("Is ") + fact + " true?");
            if (!treatmentFacts[fact]) {
                ruleSatisfied = false;
                break;
            }
        }
        if (ruleSatisfied)
        return fc_ruleTreatment[i];
    }
    return "No treatment recommendation could be determined.";
}


//Changed so that this time the system recognises the word diagnosis + the diagnosis of the backward chaining process.

std::string fc_main(const std::string &diagnosis) {

    std::string diagKey = "Diagnosis:" + diagnosis;
//So that the system finds the treatmentRules explicit treatment.

    treatmentFacts[diagKey] = true;

    std::vector<TreatmentRule> filteredTreatmentRules;
    for (const TreatmentRule &tr : treatmentRule) {
        if (!tr.ifClauses.empty() && tr.ifClauses[0] == diagKey) {
            filteredTreatmentRules.push_back(tr);
        }
    }

    if (filteredTreatmentRules.empty()) {
        return "No treatment recommendation could be determined (no matching treatment rules).";
    }
fc_clauseList.clear();
fc_ruleTreatment.clear();
//Clear the list if a first instance is wrong then check the second instance.
for (const TreatmentRule &tr : filteredTreatmentRules) {
    for (int i = 0; i < SLOTS_PER_RULE; i++) {
        if (i < tr.ifClauses.size())
        fc_clauseList.push_back(tr.ifClauses[i]);
        else
        fc_clauseList.push_back("");
    }
    fc_ruleTreatment.push_back(tr.thenTreatment);
}

std::string treatmentRemedy = process_forward();
return treatmentRemedy;
}

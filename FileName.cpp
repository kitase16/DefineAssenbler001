#include <iostream>
#include <map>
#include <vector>
#include <cstdint>
#include <string>
#include <algorithm>
#include <fstream>
#include <sstream>

struct Asscenbly {
	std::string Num;
	std::vector<std::string> Param;
};

typedef std::map < std::string, std::intmax_t> Nims;

struct Macro {
	Asscenbly Name;
	std::vector<Asscenbly> Tags;
};

int main() {

	Nims N;
	Macro M;

	std::string AName = "Assembley.Def.Asm";
	std::ifstream ifs(AName);
	if(!ifs.is_open()){
		std::cout<<"File not found: "<<AName<<std::endl;
		return -1;
	}

	std::string Tmp;

	
	std::vector<Asscenbly> Asms;
	std::vector<Macro> Macros;
	std::vector<Asscenbly> CodeLine;

	do {
		ifs >> Tmp;
		Asscenbly As;
		if (Tmp[0] == '#') {
			ifs >> Tmp;
			As.Num = Tmp;
			//std::string T2;
			std::getline(ifs, Tmp);
			std::stringstream ss;
			ss.str(Tmp);
			while (std::getline(ss, Tmp,' ')) {
				As.Param.push_back(Tmp);
			}
			Asms.push_back(As);
			As.Param.clear();
			continue;
		}
		if (Tmp[0] == '@') {

			Macro MM;
			MM.Name.Num = Tmp;
			
			while (std::getline(ifs, Tmp)) {
				if (Tmp == "@@") { break; }
				std::stringstream ss;
				ss.str(Tmp);
				std::getline(ss, Tmp, ' ');
				As.Num = Tmp;
				while (std::getline(ss, Tmp, ' ')) {
					As.Param.push_back(Tmp);
				}
				MM.Tags.push_back(As);
				As.Param.clear();
			}
			Macros.push_back(MM);
		}
		if (!Tmp.empty() && isalnum(Tmp[0])) {
			//ifs >> Tmp;
			As.Num = Tmp;
			std::getline(ifs, Tmp);
			std::stringstream ss;
			ss.str(Tmp);
			while (std::getline(ss, Tmp,' ')) {
				As.Param.push_back(Tmp);
			}
			CodeLine.push_back(As);
		}

	} while (!ifs.eof());

	//make biniary seqense

	return 0;
}
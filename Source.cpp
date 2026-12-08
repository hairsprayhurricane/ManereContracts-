#include <conio.h>
#include <ctime>
#include <fstream>
#include <iostream>
#include <sstream>
#include <string>
#include <vector>
#include <windows.h>
#include <iomanip>

//  C:\Users\ \Downloads\save.txt

using namespace std;

int completedMissionCount;
int failedMissionCount;
int completedMissionsInAtheens;
int completedMissionsInAlex;
int completedMissionsInApamea;
int completedMissionsInRoma;
int completedStoryMissionsInAtheens;
int completedStoryMissionsInAlex;
int completedStoryMissionsInApamea;
int completedStoryMissionsInRoma;
int completedMasks;
int rekrutCount;
int rekrutDeathCount;

bool isAutoSaves;
string autoSavesAddress;

vector<string>notifications;

class Libertaries
{
    string name;
    double lvl;
    double combatLvl;
    double stealthLvl;
    string rank;
    bool isOnMission;
    string currentMissionName;
    vector<string> names{ "Аквил","Мос","Нот","Нюкта","Асклепий","Дионис","Австер","Фобос","Либер","Анти","Атум","Талос","Милес","Умбра","Дикитус","Гладиус","Куаре","Албум","Ноктуа","Биггус", "Сёрпен", "Драконис","Драко", "Феррум", "Фелиб","Эго","Маллеус","Кукуло","Флюмен","Нессио" };
public:
    vector<Libertaries> mercs;

    Libertaries() {
        name = rank = currentMissionName = "none";
        lvl = combatLvl = stealthLvl = 0;
        isOnMission = false;
    }

    Libertaries(string name, double lvl, int combatLvl, int stealthLvl, bool isOnMission, string currentMissionName) {
        this->name = name;
        this->lvl = lvl;
        this->combatLvl = combatLvl;
        this->stealthLvl = stealthLvl;
        this->isOnMission = isOnMission;
        this->currentMissionName = currentMissionName;
        rank = "Новичок";
    }

    void newGame() {
        for (int i = 0; i < 3; i++) {
            while (true) {
                string newMercName = names[rand() % names.size()];
                bool isNameExist = false;
                for (int i = 0; i < mercs.size(); i++)
                {
                    if (newMercName == mercs.at(i).name) {
                        isNameExist = true;
                    }
                }
                if (isNameExist == false) {
                    mercs.push_back(Libertaries(newMercName, 1, 1, 1, false, "-"));
                    break;
                }

            }
        }
        notifications.push_back("Наставник!\nМое имя Окулус, я являюсь смотрителем ордена Маат.\nЯ еще раз от имени всего ордена, благодарю вас за многолетнюю службу нашим идеалам.\nГоды и раны может и лишили вас ваших лучших навыков,\nно ваша преданность нашему делу не отстраняет вас от помощи ордену. Я ведь прав?\nС этого дня вы становитесь Наставником. Главой отряда Флора, борцов за свободу, и охотников на орден Domini Palatinus.\nА именно на тех кто служит этому ордену, Доминитов.\nВ отряде всего пока несколько зеленых мало подготовленных добровольцев, научите их быть настоящими воинами и тенями.\nДля начала, можете отправить их на один конртакт в городе Афины, подробности о контракте вы сами увидите,\nкогда будете смотреть миссии в регионе Афины.\nЯ буду с вами связываться при любых важных событиях и выполненных контрактах.\nSub Umbra Floremus!");
    }

    void writeToFile(string address) {
        ofstream out(address);
        for (Libertaries merc : mercs) {
            out << merc.name << " " << merc.lvl << " " << merc.combatLvl << " " << merc.stealthLvl << " " << merc.rank << " " << merc.isOnMission << " " << "{ " << merc.currentMissionName << " }" << " ";
        }
        out  << endl;
        out.close();
    }

    void readFromFile(string address) {
        ifstream in(address);
        string line;

        getline(in, line);

        stringstream ss(line);

        while (ss >> name >> lvl >> combatLvl >> stealthLvl >> rank >> isOnMission) {
            currentMissionName = "";
            string trash = "", str = "";
            ss >> trash;
            ss >> str;
            currentMissionName += str;
            while (true) {
                ss >> str;
                if (str == "}") {
                    break;
                }
                else {
                    currentMissionName += " " + str;
                }
            }
            mercs.push_back(Libertaries(name, lvl, combatLvl, stealthLvl, isOnMission, currentMissionName));
        }
        in.close();

    }

    void rankCheck() {
        for (size_t i = 0; i < mercs.size(); i++) {
            mercs.at(i).lvl = mercs.at(i).combatLvl + mercs.at(i).stealthLvl;
            if (mercs.at(i).combatLvl + mercs.at(i).stealthLvl < 5) {
                mercs.at(i).rank = "Новичок";
            }
            else if (5 <= mercs.at(i).combatLvl + mercs.at(i).stealthLvl < 10) {
                mercs.at(i).rank = "Ученик";
                if (mercs.at(i).combatLvl > mercs.at(i).stealthLvl) {
                    mercs.at(i).rank = "Воин";
                }
                else {
                    mercs.at(i).rank = "Тень";
                }
            }
            else if (10 <= mercs.at(i).combatLvl + mercs.at(i).stealthLvl < 15) {
                mercs.at(i).rank = "Адепт";
                if (mercs.at(i).combatLvl > mercs.at(i).stealthLvl) {
                    mercs.at(i).rank = "Солдат";
                }
                else {
                    mercs.at(i).rank = "Призрак";
                }
            }
            else if (15 <= mercs.at(i).combatLvl + mercs.at(i).stealthLvl < 20) {
                mercs.at(i).rank = "Дикаст";
                if (mercs.at(i).combatLvl > mercs.at(i).stealthLvl) {
                    mercs.at(i).rank = "Страж";
                }
                else {
                    mercs.at(i).rank = "Фантом";
                }
            }
            else if (mercs.at(i).combatLvl + mercs.at(i).stealthLvl >= 20) {
                mercs.at(i).rank = "Мастер";
            }
        }
    }

    void printMercs() {
        rankCheck();
        cout << "Доступные рекруты:" << endl;
        for (int i = 0; i < mercs.size(); i++) {
            cout << "Имя: " << mercs.at(i).name << " Уровень: " << int(mercs.at(i).lvl) << " Боевые навыки: " << setprecision(2) << mercs.at(i).combatLvl << " Навыки скрытности: " << mercs.at(i).stealthLvl << setprecision(2) << " Ранг: " << mercs.at(i).rank;
            if (mercs.at(i).isOnMission == true) {
                cout << " - НА МИССИИ ";
                if (mercs.at(i).currentMissionName != "-") {
                    cout << mercs.at(i).currentMissionName;
                }
            }
            cout << endl;
        }
        _getch();
    }

    pair<bool, int> chooseMercsForMission(string missionName, int hardLvl, bool isStealthMission, bool isCombatMission)
    {
        rankCheck();
        int chance = 0;
        int chosen_mercenary = 1;
        Libertaries tr1 = Libertaries();
        Libertaries tr2 = Libertaries();
        Libertaries tr3 = Libertaries();
        while (true) {
            system("cls");
            cout << "Миссия: " << missionName << endl;
            cout << "Уровень сложности: " << hardLvl << endl;
            chance = ((tr1.lvl + tr1.combatLvl + tr1.stealthLvl + tr2.lvl + tr2.combatLvl + tr2.stealthLvl + tr3.lvl + tr3.combatLvl + tr3.stealthLvl)*10)/hardLvl;
            if (isStealthMission == true) {
                if (tr1.stealthLvl > tr1.combatLvl) {chance += 3;} else {chance -= 3;}
                if (tr2.stealthLvl > tr2.combatLvl) {chance += 3;} else {chance -= 3;}
                if (tr3.stealthLvl > tr3.combatLvl) {chance += 3;} else {chance -= 3;}
            }
            if (isCombatMission == true) {
                if (tr1.stealthLvl < tr1.combatLvl) {chance += 3;} else {chance -= 6;}
                if (tr2.stealthLvl < tr2.combatLvl) {chance += 3;} else {chance -= 6;}
                if (tr3.stealthLvl < tr3.combatLvl) {chance += 3;} else {chance -= 6;}
            }
            if ((chance > 100) || (hardLvl < 1)) { chance = 100; };
            if (chance < 0) { chance = 0; };
            cout << "Вероятность выполнения миссии: " << chance << "%" << endl;
            cout << "Выберите до 3 рекрутов для миссии." << endl;
            for (size_t i = 0; i < mercs.size(); ++i) {
                if ((i + 1) == chosen_mercenary) {
                    cout << ">> " << "Имя: " << mercs.at(i).name << " Уровень: " << int(mercs.at(i).lvl) << " Боевые навыки: " << setprecision(2) << mercs.at(i).combatLvl << " Навыки скрытности: " << mercs.at(i).stealthLvl << setprecision(2) << " Ранг: " << mercs.at(i).rank;
                    if (tr1.name == mercs.at(i).name) {
                        cout << " - 1";
                    }
                    if (tr2.name == mercs.at(i).name) {
                        cout << " - 2";
                    }
                    if (tr3.name == mercs.at(i).name) {
                        cout << " - 3";
                    }
                    if (mercs.at(i).isOnMission == true) {
                        cout << " - НА ДРУГОЙ МИССИИ";
                    }
                    cout << endl;
                }
                else {
                    cout << "Имя: " << mercs.at(i).name << " Уровень: " << int(mercs.at(i).lvl);
                    if (tr1.name == mercs.at(i).name) {
                        cout << " - 1";
                    }
                    else if (tr2.name == mercs.at(i).name) {
                        cout << " - 2";
                    }
                    else if (tr3.name == mercs.at(i).name) {
                        cout << " - 3";
                    }
                    if (mercs.at(i).isOnMission == true) {
                        cout << " - НА ДРУГОЙ МИССИИ";
                    }
                    cout << endl;

                }
            }
            cout << endl << "Нажмите TAB чтобы начать контракт." << endl;
            cout << "Нажмите ESC чтобы отменить." << endl;



            char pressed = _getch();
            if (pressed == 27) {
                return pair<bool, int>(false, 0);
            }
            if (pressed == 9) {
                if ((tr1.name != "none") || (tr2.name != "none") || (tr3.name != "none")) {
                    for (size_t i = 0; i < mercs.size(); ++i) {
                        if ((tr1.name == mercs.at(i).name) || (tr2.name == mercs.at(i).name) || (tr3.name == mercs.at(i).name)) {
                            mercs.at(i).isOnMission = true;
                            mercs.at(i).currentMissionName = missionName;
                        }
                    }
                    return pair<bool, int>(true, chance);
                }
                else {
                    return pair<bool, int>(false, 0);
                }
            }
            if ((pressed == 'w' || pressed == 'W' || pressed == 'ц' || pressed == 'Ц' || pressed == 72) && chosen_mercenary != 1) {
                chosen_mercenary--;
            }
            if ((pressed == 's' || pressed == 'S' || pressed == 'ы' || pressed == 'Ы' || pressed == 80) && chosen_mercenary != mercs.size()) {
                chosen_mercenary++;
            }
            if (pressed == '\r' || pressed == '\n') {
                if (mercs[chosen_mercenary - 1].isOnMission != true) {
                    if (tr1.name == mercs[chosen_mercenary - 1].name) {
                        tr1 = Libertaries();
                    }
                    else if (tr2.name == mercs[chosen_mercenary - 1].name) {
                        tr2 = Libertaries();

                    }
                    else if (tr3.name == mercs[chosen_mercenary - 1].name) {
                        tr3 = Libertaries();
                    }

                    else if (tr1.name == "none") {
                        tr1 = mercs[chosen_mercenary - 1];
                    }
                    else if (tr2.name == "none") {
                        tr2 = mercs[chosen_mercenary - 1];
                    }
                    else if (tr3.name == "none") {
                        tr3 = mercs[chosen_mercenary - 1];
                    }
                }
            }
        }
    }

    void liberaRewards(string missionName, int missionHardLvl, bool isSuccess, int typeOfMission, bool isStealthMission, bool isCombatMission) {
        if (isSuccess == true) {
            int count = 0;
            for (size_t i = 0; i < mercs.size(); i++) {
                if (mercs.at(i).currentMissionName == missionName) {
                    count++;
                }
            }
            bool takePoorDudeToSyria = false;
            for (size_t i = 0; i < mercs.size(); i++) {
                if (mercs.at(i).currentMissionName == missionName) {
                    if (typeOfMission == 26) {
                        if (takePoorDudeToSyria == false) {
                            takePoorDudeToSyria = true;
                            notifications.push_back( mercs.at(i).name + " стал ментором братства в Апамеи.");
                            mercs.erase(mercs.begin() + i);
                            break;
                        }
                    }
                    int impairment;
                    if (mercs.at(i).lvl > missionHardLvl + 3) {
                        if (mercs.at(i).lvl > missionHardLvl + 6) {
                            impairment = 5;
                        }
                        else {
                            impairment = 2;
                        }
                    }
                    else {
                        impairment = 1;
                    }
                    mercs.at(i).combatLvl += ((missionHardLvl < 6 ? missionHardLvl : (missionHardLvl < 11 ? missionHardLvl - 3 : (missionHardLvl < 18 ? missionHardLvl - 5 : missionHardLvl - 7))) + (rand() % 5 * 0.1)) / count / impairment;
                    mercs.at(i).stealthLvl += ((missionHardLvl<6 ? missionHardLvl : (missionHardLvl < 11 ? missionHardLvl - 3 : (missionHardLvl<18 ?  missionHardLvl - 5 : missionHardLvl - 7))) + (rand() % 5 * 0.1)) / count / impairment;
                    //mercs.at(i).stealthLvl += (missionHardLvl + (rand() % 5 * 0.1)) / count / impairment;
                    if (isStealthMission == true) {
                        if (mercs.at(i).lvl + 3 < missionHardLvl) {
                            mercs.at(i).stealthLvl += 0.7;
                        }
                    }
                    if (isCombatMission == true) {
                        if (mercs.at(i).lvl + 3 < missionHardLvl) {
                            mercs.at(i).combatLvl += 0.7;
                        }
                    }
                    mercs.at(i).lvl = mercs.at(i).stealthLvl + mercs.at(i).combatLvl;
                    mercs.at(i).currentMissionName = "-";
                    mercs.at(i).isOnMission = false;
                }
            }
            if (typeOfMission == 1) {
                if (mercs.size() > 20) {
                    notifications.push_back("Наставник!\nПо поводу последней вашей миссии по вербовке добровольцев, оказалось что у нас нет места его принять.\nЭтого добровольца мы отдадим другому отряду.\nПростите, что так получилось.");
                    return;
                }
                while (true) {
                    string newMercName = names[rand() % names.size()];
                    bool isNameExist = false;
                    for (int i = 0; i < mercs.size(); i++)
                    {
                        if (newMercName == mercs.at(i).name) {
                            isNameExist = true;
                        }
                    }
                    if (isNameExist == false) {
                        mercs.push_back(Libertaries(newMercName, 1, 1 + rand() % missionHardLvl, 1 + rand() % missionHardLvl, false, "-"));
                        notifications.push_back("Новый рекрут! Новичок " + newMercName + "!");
                        rekrutCount++;
                        break;
                    }

                }
            }
        }
        else {
            for (size_t i = 0; i < mercs.size(); i++) {
                if (mercs.at(i).currentMissionName == missionName) {
                    if (65 >= rand() % 101) {
                        string notification = mercs.at(i).rank + " " + mercs.at(i).name + " умер выполнняя миссию " + missionName + ".";
                        if (isStealthMission == true) {
                            if (mercs.at(i).stealthLvl < mercs.at(i).combatLvl) {
                                notification += " Его навыков скрытности не хватило для выполнения этой миссии.";
                            };
                        }
                        if (isCombatMission == true) {
                            if (mercs.at(i).stealthLvl > mercs.at(i).combatLvl) {
                                notification += " Его боевых навыков не хватило для выполнения этой миссии.";
                            };
                        }
                        mercs.erase(mercs.begin() + i);
                        i--;
                        rekrutDeathCount++;
                        notifications.push_back(notification);
                    }
                    else {
                        string notification = mercs.at(i).rank + " " + mercs.at(i).name + " чудом выжил, выполняя миссию " + missionName + ".";
                        if (isStealthMission == true) {
                            mercs.at(i).stealthLvl += 0.7;
                            if (mercs.at(i).stealthLvl > mercs.at(i).combatLvl) {
                                notification += " Его спасли навыки скрытности.";
                            };
                        }
                        if (isCombatMission == true) {
                            mercs.at(i).combatLvl += 0.7;
                            if (mercs.at(i).stealthLvl < mercs.at(i).combatLvl) {
                                notification += " Его спасли боевые навыки.";
                            };
                        }
                        mercs.at(i).lvl = mercs.at(i).stealthLvl + mercs.at(i).combatLvl;
                        mercs.at(i).currentMissionName = "-";
                        mercs.at(i).isOnMission = false;
                        notifications.push_back(notification);
                    }
                }
            }
        }
        if (mercs.size() == 1) {
            notifications.push_back("Наставник!\nУ вас резко сократилась численность вашего отряда. С одним рекрутам вам будет не легко продолжать ваши мисии.\nНаставники с других регионов отправили вам пару человек в знак поддержки.\nБудьте осторожнее с вашими людьми.");
            for (int i = 0; i < 2; i++) {
                while (true) {
                    string newMercName = names[rand() % names.size()];
                    bool isNameExist = false;
                    for (int i = 0; i < mercs.size(); i++)
                    {
                        if (newMercName == mercs.at(i).name) {
                            isNameExist = true;
                        }
                    }
                    if (isNameExist == false) {
                        mercs.push_back(Libertaries(newMercName, 1, 1, 1, false, "-"));
                        notifications.push_back("Новый рекрут! " + mercs.at(mercs.size() - 1).rank + " " + newMercName + "!");
                        rekrutCount++;
                        break;
                    }

                }
            }

        }
    }
};
Libertaries libera;

class Levels
{
    string regionName;
    int hardLvl;
    string context;
    string afterWords;
    time_t completionTme;
    string missionName;
    bool isInProgress;
    time_t launchTime;
    int typeOfMission;
    bool isStealthMission;
    bool isCombatMission;
    int probabilityOfSuccess;
public:
    vector<Levels> missionList;
    Levels() {
        missionName = "none";
        hardLvl = completionTme = typeOfMission = launchTime = probabilityOfSuccess = 0;
        context = "-";
        isInProgress = isStealthMission = isCombatMission = false;

    }
    Levels(string regionName, string missionName, int hardLvl, string context, time_t completionTme, bool isInProgress, time_t launchTime, int probabilityOfSuccess, int typeOfMission, string afterWords, bool isStealthMission, bool isCombatMission) {
        this->regionName = regionName;
        this->missionName = missionName;
        this->hardLvl = hardLvl;
        this->context = context;
        this->completionTme = completionTme;
        this->isInProgress = isInProgress;
        this->launchTime = launchTime;
        this->probabilityOfSuccess = probabilityOfSuccess;
        this->typeOfMission = typeOfMission;
        this->afterWords = afterWords;
        this->isStealthMission = isStealthMission;
        this->isCombatMission = isCombatMission;
    }

    void newGame() {
        missionList = {};

        missionList.push_back({ "Афины", "Устранить угрозу на дорогах", 1, "Мародеры и разбойники разошлись по свету после войн на севере.\nПотеряв свою старую жизнь, они не против забрать жизни у других. Помешайте их планам, проследите за отрядом разбойников до их лагеря, и совершите диверсию.", 15, false, NULL, 0, 11, "Выследив лагерь, ваши новобранцы в ночи перебили разбойников, и освободили мирных жителей. Грубо, но эффективно.", 0, 0 });

        completedMissionCount = failedMissionCount = completedMissionsInAtheens = completedMissionsInAlex = completedMissionsInApamea = completedMissionsInRoma = completedStoryMissionsInAtheens = completedStoryMissionsInAlex = completedStoryMissionsInApamea = completedStoryMissionsInRoma  = completedMasks = rekrutCount = rekrutDeathCount = 0;

        isAutoSaves = false;
        autoSavesAddress = "-";
    }

    string replaceToSlash(string& str) {
        for (size_t i = 0; i < str.size(); i++) {
            if (str[i] == '\n') {
                str[i] = '/';
            }
        }
        return str;
    }
    string replaceToBackSlash(string& str) {
        for (size_t i = 0; i < str.size(); i++) {
            if (str[i] == '/') {
                str[i] = '\n';
            }
        }
        return str;
    }

    void writeToFile(string address) {
        ofstream out(address, ios::app);
        for (Levels mission : missionList) {
            out << mission.regionName << " " << "{ " << replaceToSlash(mission.missionName) << " }" << " " << mission.hardLvl << " " << "{ " << replaceToSlash(mission.context) << " }" << " " << mission.completionTme << " " << mission.isInProgress << " " << mission.launchTime << " " << mission.probabilityOfSuccess << " " << mission.typeOfMission << " " << "{ " << replaceToSlash(mission.afterWords) << " }" << " " << mission.isStealthMission << " " << mission.isCombatMission << " ";
        }
        out << " END" << endl;
        out << completedMissionCount << " " << failedMissionCount << " " << completedMissionsInAtheens << " " << completedMissionsInAlex << " " << completedMissionsInApamea << " " << completedMissionsInRoma << " " << completedStoryMissionsInAtheens << " " << completedStoryMissionsInAlex << " " << completedStoryMissionsInApamea << " " << completedStoryMissionsInRoma << " " << completedMasks << " " << rekrutCount << " " << rekrutDeathCount << " ";
        out << " END" << endl;
        out << autoSavesAddress << " " << isAutoSaves;
        out << " END" << endl;
        for (string str : notifications) {
            out << "{ ";
            for (size_t i = 0; i < str.size(); i++)
            {
                replaceToSlash(str);
            }
            out << str;
            out << " } ";
        }
        out << " END" << endl;
        out.close();
    }

    void readFromFile(string address) {
        ifstream in(address);
        string line1 = "", line2 = "", line3 = "", line4 = "", line5 = "";
        getline(in, line1);

        string data;
        while (in >> data) {
            if (data == "END") break;
            line2 += data + " ";
        }

        while (in >> data && data != "END") {
            line3 += data + " ";
        }
        stringstream readLine3(line3);
        readLine3 >> completedMissionCount >> failedMissionCount >> completedMissionsInAtheens >> completedMissionsInAlex >> completedMissionsInApamea >> completedMissionsInRoma >> completedStoryMissionsInAtheens >> completedStoryMissionsInAlex >> completedStoryMissionsInApamea >> completedStoryMissionsInRoma >> completedMasks >> rekrutCount >> rekrutDeathCount;

        while (in >> data && data != "END") {
            line4 += data + " ";
        }
        stringstream readLine4(line4);
        readLine4 >> autoSavesAddress >> isAutoSaves;

        while (in >> data && data != "END") {
            line5 += data + " ";
        }


        stringstream readLine2(line2);
        char trash;
        string str;
        while (readLine2 >> regionName) {
            missionName = context = afterWords = "";
            readLine2 >> trash;
            readLine2 >> str;
            missionName += str;
            while (true) {
                readLine2 >> str;
                if (str == "}") {
                    break;
                }
                missionName += " " + str;
            }
            readLine2 >> hardLvl;
            readLine2 >> trash;
            readLine2 >> str;
            context += str;
            while (true) {
                readLine2 >> str;
                if (str == "}") {
                    break;
                }
                replaceToBackSlash(str);
                context += " " + str;
            }
            readLine2 >> completionTme >> isInProgress >> launchTime >> probabilityOfSuccess >> typeOfMission;
            readLine2 >> trash;
            readLine2 >> str;
            afterWords += str;
            while (true) {
                readLine2 >> str;
                if (str == "}") {
                    break;
                }
                replaceToBackSlash(str);
                afterWords += " " + str;
            }
            readLine2 >> isStealthMission >> isCombatMission;
            missionList.push_back(Levels(regionName, missionName, hardLvl, context, completionTme, isInProgress, launchTime, probabilityOfSuccess, typeOfMission, afterWords, isStealthMission, isCombatMission));
        }

        stringstream readLine5(line5);
        string text = "";
        while (readLine5 >> trash) {
            while (true) {
                readLine5 >> str;
                if (str == "}") {
                    notifications.push_back(text);
                    text = "";
                    break;
                }
                else {
                    replaceToBackSlash(str);
                    text += str + " ";
                }
            }
        }
        in.close();
    }

    void chooseRegion() {
        vector<string> options;
        for (size_t i = 0; i < missionList.size(); i++) {
            bool isUnique = true;

            for (size_t j = 0; j < options.size(); j++) {
                if (missionList[i].regionName == options[j]) {
                    isUnique = false;
                    break;
                }
            }

            if (isUnique) {
                options.push_back(missionList[i].regionName);
            }
        }
        int counter = 1, index;
        while (true)
        {
            system("cls");
            for (size_t i = 0; i < options.size(); ++i)
            {
                if ((i + 1) == counter) {
                    cout << ">> " << options[i] << endl;
                    index = i;
                }
                else {
                    cout << options[i] << endl;
                }
            }
            char pressed = _getch();
            if (pressed == 27)
                return;
            if ((pressed == 'w' || pressed == 'W' || pressed == 'ц' || pressed == 'Ц' || pressed == 72) && counter != 1)
                counter--;
            if ((pressed == 's' || pressed == 'S' || pressed == 'ы' || pressed == 'Ы' || pressed == 80) && counter != options.size())
                counter++;
            if (pressed == '\r' || pressed == '\n') {
                system("cls");
                chooseMission(options[index]);
            }
        }
    }

    void chooseMission(string regionName) {
        int counter = 1, chosen_mission = counter;
        int index;
        vector<Levels> missionNames;
        for (const Levels& mission : missionList) {
            if (mission.regionName == regionName) {
                missionNames.push_back(mission);
            }
        }
        while (true) {
            system("cls");
            bool isAnalog = false;
            for (size_t i = 0; i < missionNames.size(); ++i) {
                levelsStatusChecker();
                if ((i + 1) == counter) {
                    cout << ">> " << missionNames[i].missionName;
                    if (missionNames[i].isInProgress == true) {
                        cout << " - ВЫПОЛНЯЕТСЯ";
                    }
                    cout << endl;
                }
                else {
                    cout << missionNames[i].missionName;
                    if (missionNames[i].isInProgress == true) {
                        cout << " - ВЫПОЛНЯЕТСЯ";
                    }
                    cout << endl;
                }
                index = i;
            }
            char pressed = _getch();
            if (pressed == 27) {
                break;
            }
            if ((pressed == 'w' || pressed == 'W' || pressed == 'ц' || pressed == 'Ц' || pressed == 72) && counter != 1) {
                counter--;
            }
            if ((pressed == 's' || pressed == 'S' || pressed == 'ы' || pressed == 'Ы' || pressed == 80) && counter != missionNames.size()) {
                counter++;
            }
            if (pressed == '\r' || pressed == '\n') {
                chosen_mission = counter;
                if (missionNames[chosen_mission - 1].isInProgress == false) {
                    for (int i = 0; i < missionList.size(); i++)
                    {
                        if (missionList.at(i).missionName == missionNames[chosen_mission - 1].missionName) {
                            setUpMission(missionList.at(i));
                            break;
                        }
                    }
                    break;
                }
                else {
                    for (int i = 0; i < missionList.size(); i++)
                    {
                        if (missionList.at(i).missionName == missionNames[chosen_mission - 1].missionName) {
                            seeMissionProgress(missionList.at(i));
                            break;
                        }
                    }
                    break;
                }
            }
        }
    }

    void setUpMission(Levels& lvl) {
        system("cls");
        cout << "Вы выбрали миссию: " << lvl.missionName << endl;
        cout << "Уровень сложности: " << lvl.hardLvl << endl;
        cout << "Время прохождения: ";
        secondsToTime(lvl.completionTme);
        cout << endl;
        cout << "Сообщение наставнику: " << lvl.context << endl;
        cout << "Нажмите ENTER для продолжения." << endl << endl;
        bool isAnalog = false;
        for (size_t i = 0; i < missionList.size(); i++)
        {
            if ((lvl.missionName!=missionList.at(i).missionName)&&(lvl.typeOfMission == missionList.at(i).typeOfMission)&&(lvl.typeOfMission>9)&& (missionList.at(i).isInProgress == true)) {
                cout << "ВЫПОЛНЯЕТСЯ АЛЬТЕРНАТИВНОЕ, ВЫБРАТЬ НЕВОЗМОЖНО" << endl;
                isAnalog = true;
            }
        }
        while (true) {
            char pressed = _getch();
            if ((pressed == '\r' || pressed == '\n')&&(isAnalog == false)) {
                break;
            }
            if (pressed == 27) {
                return;
            }
        }
        system("cls");
        auto result = libera.chooseMercsForMission(lvl.missionName, lvl.hardLvl, lvl.isStealthMission, isCombatMission);
        if (result.first != false) {
            lvl.probabilityOfSuccess =  result.second;
            lvl.launchTime = time(nullptr);
            lvl.isInProgress = true;
            if (isAutoSaves == true) {
                libera.writeToFile(autoSavesAddress);
                writeToFile(autoSavesAddress);
            }
        }


    }

    void secondsToTime(int seconds) {
        int hours = seconds / 3600;
        seconds %= 3600;
        int minutes = seconds / 60;
        seconds %= 60;
        if (hours == 0) {
            cout << minutes << " минут " << seconds << " секунд" << endl;
        }
        else {
            cout << hours << " часов " << minutes << " минут " << seconds << " секунд" << endl;
        }
    }

    void seeMissionProgress(Levels& lvl) {
        bool shouldExit = false;
        while (!_kbhit()) {
            system("cls");
            cout << "МИССИЯ ВЫПОЛНЯЕТСЯ" << endl << endl;
            cout << "Вы выбрали миссию: " << lvl.missionName << endl;
            cout << "Уровень сложности: " << lvl.hardLvl << endl;
            cout << "Время прохождения: ";
            secondsToTime(lvl.completionTme);
            cout << "Осталось времени: ";
            secondsToTime(lvl.completionTme - (time(nullptr) - lvl.launchTime));
            cout << endl;
            cout << "Вероятность выполнения: ";
            if (lvl.probabilityOfSuccess > 100) {
                cout << "100";
            }
            else {
                cout << lvl.probabilityOfSuccess;
            }
            cout << "%" << endl;
            cout << "Сообщение наставнику: " << lvl.context << endl;
            cout << endl;
            if (lvl.completionTme - (time(nullptr) - lvl.launchTime) <= 0) {
                levelsStatusChecker();
                break;
            }
            Sleep(1000);
        }
    }

    void casualMission(string regionName) {
        if (regionName == "Афины") {
            missionList.push_back({ "Афины", "Вернуть конфискованный товар", 2, "У торговцев постоянно неприятности с властями Греции, у них постоянно конфисковывают товар, который они бы хотели вернуть.", 60, false, NULL, 0, 3, "Рекрутам удалось вернуть конфискованный товар.", 1, 0 });
            missionList.push_back({ "Афины", "Перехватить курьера", 1, "Нам удалось выяснить, что через Афины, в сторону центра Рима доминиты доставляют информацию с севера, найдите и перехватите одного из таких курьеров, и заберите ценные документы.", 55, false, NULL, 0, 3, "Нам удалось получить документы о ситуации на Апамее и севере, такая информация может понадобиться нашим братьям по оружию на севере.", 1, 0 });
            missionList.push_back({ "Афины", "Найти пропавших жителей", 1, "После нашего появления в Афинах, римляне и доминиты могут похищать людей на допросы, осмотры, или может быть еще хуже. Родственники или знакомые несчастных хотели бы вернуть их в целости и сохранности.", 90, false, NULL, 0, 3, "Добровольцам удалось найти нескольких пропавших, среди них были и знакомые лица.", 0, 1 });
            missionList.push_back({ "Афины", "Поиск рекрутов 1", 1, "Работы много, сомневаюсь, что нескольких человек хватит для решения стольких проблем.\nОтправьте своих людей на поиск новых рекрутов.",30, false, NULL, 0, 1, "Было много кандидатов, надеюсь, что этот вас не подведет.", 0, 0 });
        }
        else if (regionName == "Апамея") {
            missionList.push_back({ "Апамея", "Перевезти медикаменты", 7, "Из-за гражданской войны всем сторонам не хватает повязок, лекарств, трав и так далее. Для того и нужны мы. Перевезите и обеспечьте сохранность медикаментов с севера и юга апамейским врачам.", 120, false, NULL, 0, 3, "Медикаменты были доставлены врачам.", 0, 1 });
            missionList.push_back({ "Апамея", "Остановить мародеров", 10, "Благодаря войнам происходит много хороших вещей, но бывают и плохие. Например, из-за них появляются мародеры, убивающие и грабящие людей. Чем дольше война, тем их больше. Благодаря знакомым, мы знаем потенциальные расположения некоторых лагерей за городом. Рекруты знают, что делать.", 80, false, NULL, 0, 3, "Парой отрядов меньше, впереди еще больше, наставник.", 0, 1 });
            missionList.push_back({ "Апамея", "Выследить агентов доминитов", 8, "Ордену Dominus нужны сведения о регионах, как и нам. По городу перемещаются их агенты и пытаются пронюхать информацию о регионе. Незаметно и тихо выследите и помешайте им.", 90, false, NULL, 0, 3, "Рекрутам удалось остановить нескольких агентов доминитов.", 1, 0 });
            missionList.push_back({ "Апамея", "Уничтожить склады с оружием", 12, "На западе города римляне держат склады с оружием. Это оружие может помешать нам и революционерам. Устройте диверсию на одном из таких складов.", 100, false, NULL, 0, 3, "Рекрутам удалось обезоружить на время римлян.", 0, 1 });
            missionList.push_back({ "Апамея", "Охрана", 15, "Жизнь на востоке не спокойная, люди с влиянием опасаются за свою жизнь. И не зря. Помогите одному обезопасить себя", 120, false, NULL, 0, 3, "Пришлось попачкать руки, но оно того стоило.", 0, 1 });
        }
        else if (regionName == "Александрия") {
            missionList.push_back({ "Александрия", "Поиск рекрутов 15", 13, "Новый мегаполис, больше работы. Найдите еще одного помощника.", 90, false, NULL, 0, 1, "Было много кандидатов, надеюсь, что этот вас не подведет.", 0, 0 });
            missionList.push_back({ "Александрия", "Поиск рекрутов 16", 13, "Новый мегаполис, больше работы. Найдите еще одного помощника.", 90, false, NULL, 0, 1, "Было много кандидатов, надеюсь, что этот вас не подведет.", 0, 0 });
            missionList.push_back({ "Александрия", "Помощь с побегом", 14, "Римская власть угнетает поэтов, писателей и очень свободных людей. Помогите этим людям бежать из Александрии.", 120, false, NULL, 0, 3, "Люди нас не забудут.", 1, 0 });
            missionList.push_back({ "Александрия", "Поиск предателей", 12, "Бюро, услышав истории из Афин, боится повторить судьбу магистра Ойзиса и его людей. Помогите местному бюро найти предателей.", 140, false, NULL, 0, 3, "Рекрутам удалось найти несколько подозрительных улик. Пусть бюро само решит, что с этим делать", 1, 0 });
            missionList.push_back({ "Александрия", "Спасение братьев по оружию", 13, "Бюро потеряло нескольких людей в городе. Помогите найти наших братьев.", 100, false, NULL, 0, 3, "Рекрутам удалось спасти нескольких молодых рекрутов от проблем.", 0, 1 });
            missionList.push_back({ "Александрия", "Помощь ремесленникам", 12, "На востоке от Александрии есть настоящие джунгли, в которых обитает много дичи. Помогите ремесленникам и достаньте шкуры для снаряжения.", 180, false, NULL, 0, 3, "Ваши люди достали шкуры, часть этих шкур пойдет на снаряжение для ордена.", 1, 1 });
            missionList.push_back({ "Александрия", "Охота на лагеря", 14, "Вокруг Александрии, особенно на юге, полно лагерей разбойников. Пусть ваши люди вспомнят прошлое.", 80, false, NULL, 0, 3, "Со времен Афин ваши люди многому научились, наставник.", 0, 1 });
        }
        else if (regionName == "Рим") {
            missionList.push_back({ "Рим", "Поиск рекрутов 17", 16, "Новый мегаполис, больше работы. Найдите еще одного помощника.", 120, false, NULL, 0, 1, "Было много кандидатов, надеюсь, что этот вас не подведет.", 0, 0 });
            missionList.push_back({ "Рим", "Поиск рекрутов 18", 16, "Новый мегаполис, больше работы. Найдите еще одного помощника.", 120, false, NULL, 0, 1, "Было много кандидатов, надеюсь, что этот вас не подведет.", 0, 0 });
            missionList.push_back({ "Рим", "Устранить политика", 17, "В Риме есть огромное количество политиков. Часть из них подкупны и подчиняются доминитам. Есть некоторые, которые поддерживают доминитов, вы знаете, что с ними сделать.", 140, false, NULL, 0, 3, "Власть доминитов в Риме немного уменьшилась.", 0, 0 });
            missionList.push_back({ "Рим", "Проникновение в высокие чины", 16, "Мы знаем, что верхушка Рима владеет знаниями, недоступными нашему ордену. Внедрите своих людей в группу политиков, чтобы они получили секретную информацию.", 200, false, NULL, 0, 3, "Ваши рекруты смогли разговорить нескольких правителей касательно информации за пределами Рима. Нашим братьям по оружию понадобится такая информация.", 1, 0 });
            missionList.push_back({ "Рим", "Освободить рабов", 16, "Колизей - самое захватывающее место в империи, в котором держат сотни рабов, которые либо борются насмерть, либо помогают тем, кто борется насмерть. Отправьте своих людей в колизей, чтобы освободить людей на свободу.", 200, false, NULL, 0, 3, "Часть рабов освободить рекрутам удалось.", 1, 0 });
        }
    }

    void levelsStatusChecker() {
        for (size_t i = 0; i < missionList.size(); i++) {
            if ((missionList.at(i).isInProgress == true) && (missionList.at(i).completionTme + missionList.at(i).launchTime <= time(nullptr))) {
                if (completedMissionCount < 6) {
                    missionList.at(i).probabilityOfSuccess += 10;
                }
                if (missionList.at(i).probabilityOfSuccess >= rand() % 101) {

                    missionList.at(i).isInProgress = false;
                    libera.liberaRewards(missionList.at(i).missionName, missionList.at(i).hardLvl, true, missionList.at(i).typeOfMission, missionList.at(i).isStealthMission, missionList.at(i).isCombatMission);

                    if (missionList.at(i).regionName == "Афины" && missionList.at(i).typeOfMission<10) { completedMissionsInAtheens++; }
                    else if (missionList.at(i).regionName == "Александрия" && missionList.at(i).typeOfMission < 10) { completedMissionsInAlex++; }
                    else if (missionList.at(i).regionName == "Апамея" && missionList.at(i).typeOfMission < 10) { completedMissionsInApamea++; }
                    else if (missionList.at(i).regionName == "Рим" && missionList.at(i).typeOfMission < 10) { completedMissionsInRoma++; }

                    if (completedStoryMissionsInAtheens == 0) {
                        missionList.push_back({ "Афины", "Поиск работы", 0, "Спася жителей города Афины из лагеря разбойников, ваш отряд начали уважать и узнавать в городе.\nМожет только в северной части города, откуда и было большинство спасенных жителей. Пройдите по городу и поговорите с людьми по поводу помощи, или же, контрактов.", 5, false, NULL, 0, 2, "Нам удалось найти несколько контрактов.", 0, 0 });
                    }
                    if (completedMissionCount == 6) {
                        notifications.push_back({"Наставник!\nМогу сказать что ваши люди быстро растут. Вместе они армия.\nНо стоит упомянуть, что если вы отправляете одного человека, то он учится за нескольких. А два рекрута за трех.\nТак, ваши люди будут расти быстрее."});
                        missionList.push_back({ "Афины", "Поиск рекрутов 3", 3, "Работы много, сомневаюсь что нескольких человек хватит для решения стольких проблем.\nОтправьте своих людей на поиск новых добровольцев.", 50, false, NULL, 0, 1, "Было много кандидатов, надеюсь этот вас не подведет.", 0, 0 });
                        missionList.push_back({ "Афины", "Поиск рекрутов 4", 6, "Работы много, сомневаюсь что нескольких человек хватит для решения стольких проблем.\nОтправьте своих людей на поиск новых добровольцев.", 50, false, NULL, 0, 1, "Было много кандидатов, надеюсь этот вас не подведет.", 0, 0 });
                        missionList.push_back({ "Афины", "Охрана", 5, "С нами начинают связываться некоторые богатые личности или даже граждане иногда нуждаются в защите. Обычные наемники могут им не подойти, возможно из-за их умений, возможно из-за ненадежности. Тут на сцену выходит наш орден и ваши рекруты.", 60, false, NULL, 0, 3, "Пришлось попачкать руки, но оно того стоило.", 0, 1 });
                        missionList.push_back({ "Афины", "Охота на голубей", 6, "Доминиты несколько недель назад овладели новым способом передавать данные.\nОни натренировали голубей переносить письма с разными данными на крыши башен или высоких домов.\nВаши рекруты должны аккуратно и незаметно побобраться к таким голубям и забрать сведения.", 60, false, NULL, 0, 3, "Вашим рекрутам удалось перехватить голубей доминитов.", 1, 0 });
                    }


                    completedMissionCount++;

                    if ((completedStoryMissionsInAtheens == 2)&&(completedMissionCount>=4)) {
                        for (size_t j = 0; j < missionList.size(); j++)
                        {
                            if (missionList.at(j).typeOfMission == 13) {
                                break;
                            }
                            if (j == missionList.size() - 1) {
                                missionList.push_back({ "Афины", "Поиск рекрутов 2", 1, "Работы много, сомневаюсь что нескольких человек хватит для решения стольких проблем.\nОтправьте своих людей на поиск новых добровольцев.", 50, false, NULL, 0, 1, "Было много кандидатов, надеюсь этот вас не подведет.", 0, 0 });
                                notifications.push_back("Известность ордена, или же неких тайных наемников, начинает расти.");
                                notifications.push_back("Наставник!\nПоработав в городе, удалось узнать несколько подробностей по поводу агентов, которые отвечали за бюро в Афинах.\nИх держат в тюрьме за городом, тюрьма называется Винкула судя по всему, они там уже несколько недель.\nИх надо срочно вытаскивать.\nНаставник, я бы на вашем месте, отправил бы ваших людей бы ночью. Скрываясь в тенях,\nони могли бы тихо вытащить несчастливчиков. Но важно чтобы ваши люди успели научиться скрытным навыкам,\nиначе спасение может пойти не по плану.\nМожете рискнуть пойти на штурм, если ваши люди успели научиться нужным боевым навыкам.\nВыбор за вами, наставник.");
                                missionList.push_back({ "Афины", "Проникновение в тюрьму", 3, "Как я вам говорил в последнем письме, агенты хранятся в тюрьме за городом.\nПроникните ночью в тюрьму, и спасите агентов.\nЛибо, попробуйте пойти на штурм в другой миссии.", 60, false, NULL, 0, 13, "Наставник!\nВашим рекрутам удалось пробраться в тюрьму, и спасти агентов.\nК сожалению, когда из всех 7 агентов, 5 погибло пока нас не было, и 1 во время побега,\nот ран которые ему нанесли перед приходом рекрутов.\nЕдинственный виживший, оказался магистром ордена, Ойзис, он должен с вами скоро связаться.", 1, 0 });
                                missionList.push_back({ "Афины", "Штурм тюрьмы", 5, "Как я вам говорил в последнем письме, агенты хранятся в тюрьме за городом. Нападите на тюрьму средь бал дня, перережьте охрану со скоростью ветра, и спасите агентов.\nЭто будет шумно и сложно, если ваши люди не готовы. Либо, попробуйте скрытный подход в другой миссии.", 90, false, NULL, 0, 13, "Наставник!\nВашим рекрутам удалось штурмануть тюрьму, и спасти агентов.\nК сожалению, когда из всех 7 агентов, 5 погибло пока нас не было, и 1 во время побега, от ран которые ему нанесли перед приходом рекрутов.\nЕдинственный выживший, оказался магистром ордена, Ойзис, он должен с вами скоро связаться.", 0, 1 });
                            }

                        }
                    }

                    notifications.push_back("Миссия " + missionList.at(i).missionName + " выполнена!" + "\n" + missionList.at(i).afterWords);

                    if (missionList.at(i).typeOfMission == 2) {
                        casualMission(missionList.at(i).regionName);
                        notifications.push_back(missionList.at(i).regionName + ": Новые контракты!");
                    }
                    if (missionList.at(i).typeOfMission > 9) {
                        storyMissions(missionList.at(i).typeOfMission, missionList.at(i).missionName);
                        break;
                    }
                    if (missionList.at(i).typeOfMission != 3) {
                        missionList.erase(missionList.begin() + i);
                    }
                }
                else {
                    missionList.at(i).isInProgress = false;
                    failedMissionCount++;
                    notifications.push_back("Миссия " + missionList.at(i).missionName + " провалена.");
                    libera.liberaRewards(missionList.at(i).missionName, missionList.at(i).hardLvl, false, missionList.at(i).typeOfMission, missionList.at(i).isStealthMission, missionList.at(i).isCombatMission);
                }
            }
        }
    }


    vector<Levels> storyMissionsList;

    void pushStoryMissions() {
        storyMissionsList.push_back({ "Афины", "Связаться с агентами", 0, "Когда-то в Афинах находилось бюро нашего ордена.\nЗа последние несколько лет оттуда не приходило никаких новостей.\nОтправьтесь и разузнайте, что случилось с бюро.", 40, false, NULL, 0, 12, "Найдя бюро, оно оказалось разгромленным. Почти все документы в бюро оказались сожжены.\nК счастью, часть документов сгорели не полностью, а скрытые документы вовсе не нашли.\nИзучив их, оказалось, что бюро пыталось выследить одного из членов ордена Domini Palatinus, известного под именем Акипитер.\nЧто стало с агентами? Боюсь, нам придется задержаться в Афинах, чтобы это выяснить.", 0, 0 });
        storyMissionsList.push_back({ "Афины", "Осмотреть архивы", 6, "\nНаставник!\nМагистр Ойзис передал нам информацию о цели. Им удалось выяснить, что он молодой, мужчина, грек.\nДолгое время был помощником местного правителя. 5 лет назад его изгнали из Афин по неизвестной причине.\nСпустя время, правитель погиб, и на его место поставили нового правителя,\nкоторый выполняет все указания от этого члена ордена.\nЭтой информации нам должно хватить, чтобы осмотреть архивы.", 180, false, NULL, 0, 14, "Осмотрев архивы, нам удалось узнать: его имя - Офион. Мастер - убийца. Охотник на членов нашего ордена.\nПока он был помощником правителя, он ездил по всей Греции и по указаниям правителей охотился на наш орден.\nОн был мастерским шпионом, умевшим в нужное время стать нужным человеком.\nПохоже, он что-то не поделил с его правителем,\nи убив его, стал правителем, отдавая приказы через своего правителя - марионетку.", 0, 0 });
        storyMissionsList.push_back({ "Афины", "Допрос правителя", 7, "Наша цель в Афинах служит новому архонту Афин.\nЕдинственный способ узнать его местоположение - допросить правителя.\nЧтобы это сделать, выкрадите его посреди ночи, доставьте в тайное место к магистру Ойзису.", 200, false, NULL, 0, 15, "Нам удалось достать правителя и с небольшим трудом доставить к магистру.\nПравитель с трудом, но рассказал нам про цель. Офион, цель, был тем самым предателем ордена.\nСейчас он пытается натравить ваш отряд на лагерь разбойников за пределами Афин, готовит засаду.\nПохоже, он был главой тех разбойников, которых перерезал ваш отряд в самом начале обучения.\nЗабавно, недавно я узнал о контракте, избавиться от разбойников за городом.\nПохоже, он хочет реванша.", 1, 0 });
        storyMissionsList.push_back({ "Афины", "Убить лжепредателя", 8, "\nНаставник!\nМы получили контракт, за пределами города находится отряд разбойников, возглавляемый нашей целью.\nМы знаем, что это засада, надо готовиться к бою.", 300, false, NULL, 0, 16, "Наставник!\nС трудом, но ваши рекруты пережили засаду.\nНесколько разбойников, несколько отрядов доминитов. Офион.\nПоследнее, что сказал змей, это только начала гибели нашего ордена.\nОфион мертв, правитель пропал. Надо выбрать нового правителя.\nМагистр Ойзис позаботится о поиске нового, надежного правителя.", 0, 1 });
        storyMissionsList.push_back({ "Апамея", "Найти Амата", 9, "Амат - революционер, глава частного сопротивления.\nСовсем недавно он устроил гражданускую войну внутри города.\nНам нужно найти способ связаться с ним. Скорее всего придется пойти против его людей, и если так,\nто нужно пойти с минимальными потерями с обоих сторон.\nНужно ему передать что мы некий тайный орден с юга, и хотим помочь его борьбе с римлянами.\nКто знает что может случится.", 120, false, NULL, 0, 22, "Обыскивая штабы в городе, рекруты смогли найти главный штаб, и найти Амат.\nКрайне осторожно подбирая слова при разговоре с таким человеком, рекруты смогли кое чего добиться и узнать.\nАмат борится против империи, однако со стороны империи с ним борется малоизвестный полководец по прозвищу Антис.\nАмат был когда то связан с Анатисом, но большего мы узнать пока не смогли.\nКстати, чтобы узнать больше информации...", 1, 0 });
        storyMissionsList.push_back({ "Апамея", "Напасть на храм", 11, "Поговорив с лидером сопротивления, мы узнали про правую руку Антиса, известного как Декстр Антис.\nОн выполняет всю грязную работу своего босса, в том числе воруя людей в далекие лагеря за городом.\nЧтобы выследить Антиса, нам нужно покончить с ним, по просьбе Амата.\nЦель должна находится в храме Марса на одной из гор в городе.", 160, false, NULL, 0, 23, "Рекруты добрались до цели, после нанесения последнего удара, он резко разговорился.\nНаша цель занималась департацией людей за пределы города, в сторону Александрии,\nАфин и центра Рима, чтобы, как он заявил, спасти людей от гнева Януса, бога времени.\nСамое интересное что сказала наша цель, что Антиса не существует. Больше узнать не удалось. Янус и Оркус забрали его быстрее чем он успел договорить.", 1, 1 });
        storyMissionsList.push_back({ "Апамея", "Поиск информации", 13, "Декстр Антис, помощник полководца Антис, заявил, что полководца Антиса не существует.\nЗа все время работы в регионе, рекруты ничего не слышали об этом полководце не от Амата или его людей.\nНаставник, мое предчуствие говорит что нас пытаются обмануть, нас пытаются сделать марионетками какого то революционера.\nОтправьте своих людей осмотреть все архивы в городе, поспрашивать всех новых знакомых,\nдостать как можно больше информации об Амате и Антисе.", 200, false, NULL, 0, 24, "Рекруты перевернули весь город вверх дном, досталали как можно больше информации об политических личностях в Апамеях.\nАмат оказался очень таинственным человеком с очень туманным прошлым. Амат раньше был римским полководцем, командывал отрядами на самом востоке империи.\nПо письмам от римских шпионов лежащим в архивах Апамеи, Амат связался с неким орденом, и позже предал римлян.\nНаставник, Декстр Антис спасал людей из Апамеи, от Амата.", 0, 0 });
        storyMissionsList.push_back({ "Апамея", "Убить революционера", 15, "Наставник,\nСогласно полученной информации, Амат все это время был членом ордена доминитов,\nон использовал нас чтобы избавиться от одного из его противников.\nАмат должен быть убит, наставник. И он должен быть убит в тени от глаз его людей. Чтобы испугать его людей.\nРимские солдаты доведут войну до конца.", 300, false, NULL, 0, 25, "Амат погиб в своем штабе, от рук ваших рекрутов.\nРим победит в войне, но чтобы доминиты больше не пытались суваться в Апамею, отправьте своих лучших людей, чтобы они создали местное бюро ордена.\nЭто будет обозначать что один из ваших членов ордена, станет ментаром ордена, и будет управлять местным бюро.", 1, 0 });
        storyMissionsList.push_back({ "Апамея", "Создать штаб в Апамеи", 0, "Римляне выигрывают войну в Апамеи, на какое то время в Апамеи настанет мир.\nМир не будет долгим, доминиты скоро вернутся в регион. Чтобы это предотовратить, отправьте своих людей на создание местного бюро ордена.\nОдин из тех кого вы отправите, останется в регионе и станет магистром, остальные помогут ему, но потом вернутся.", 400, false, NULL, 0, 26, "Наставник!\nБлагодаря вам, в Апамеи новый глава ордена. Вашего рекрута теперь зовут Яма, и он магистр ордена в восточной римский империи.\nГражданская война пока не кончилась, поэтому мы продолжим дело в Апамеи.", 1, 0 });
        storyMissionsList.push_back({ "Александрия", "Выследить агента доминитов", 11, "В Александрии наш орден противостоит ордену доминитов. С нашим приходом,\nмы можем полностью устранить их влияние.\nМы знаем людей, с которыми был связан один из агентов доминитов,\nпо цепочке из обычных людей дойдите до одного из агентов доминитов.", 140, false, NULL, 0, 32, "После того как рекрутам удалось выследить одного из агентов доминитов, нам удалось выяснить, что у ордена доминитов есть небольшая элитная армия, и к этой армии собирается присоединиться флот.", 1, 0 });
        storyMissionsList.push_back({ "Александрия", "Остановить производство кораблей", 12, "На севере Александрии доминиты сотрудничая с местными лодочниками и кораблестроителями,\nстроят свой флот.\nНайдите кораблестроителей и по хорошему объясните им, почему им надо прекратить производство,\nесли они не могут остановиться по своему желанию, поможем им.", 180, false, NULL, 0, 33, "Некоторые кораблестроители строят корабли для доминитов за деньги, за счет денег бюро удалось их переубедить.\nДругие кораблестроители, которые не настолько влиятельные, продолжают свое дело из-за угроз со стороны подкупленных орденом пиратов.", 0, 0 });
        storyMissionsList.push_back({ "Александрия", "Напасть на пиратские бухты", 14, "В Средиземном море плавает большое количество разных судов. Среди них и те, которые их грабят.\nНекоторые пираты грабят добычу, деля ее с доминитами. Местное бюро знает о положении нескольких пиратских бухт,\nотправьте своих людей и людей из бюро, чтобы узнать больше о влиянии доминитов на средиземноморских пиратов.", 250, false, NULL, 0, 34, "Спустя небольшое расследование, ордену удалось узнать сведения о доминитах и пиратах.\nТекущий глава крупной сети пиратов является одним из магистров доминитов. Все свое время он проводит на своем корабле Аквила, между Апамеей и Александрией.\nУ нас есть вариант, как туда попасть...", 1, 1 });
        storyMissionsList.push_back({ "Александрия", "Штурм пиратского корабля доминитов ", 16, "\nНаставник!\nМестное бюро может предоставить нам угнанный пиратский корабль и дать пару людей в качестве моряков.\nМожно дождаться тумана и ночи, чтобы тихо подойти к кораблю главы доминитов-пиратов.\nСведения, которые мы получили, говорят, что победить корабль в честном бою будет невозможно. Но есть идея.\nКаждый раз, когда наш корабль будет подходить очень близко к кораблю, ваши рекруты могут перепрыгивать на корабль,\nи избавляться от команды пиратов.\nИ так до тех пор, пока не останется только доминит.", 400, false, NULL, 0, 35, "Как только наш корабль стал подходить к кораблю доминита, начался бой.\nНаш корабль усыпали стрелами, моряки еле защищались, но собравшись с силами, пошли на таран.\nПротаранить не удалось, однако рекрутам удалось перебраться на корабль доминитов. Со скоростью ветра, прожженные ассассины показали пиратам и доминиту свои навыки.\nБой был выигран.\nБез главы пиратов-доминита, доминиты могут только мечтать о собственном флоте.", 0, 1 });
        storyMissionsList.push_back({ "Александрия", "Проникновение на пиратский корабль доминитов", 15, "\nНаставник!\nМагистр доминитов прячется на своем корабле где-то в море.\nСведения, которые мы получили, говорят, что к кораблю иногда подплывают корабли с припасами из порта Александрии.\nТайно пробиритесь на один из таких кораблей, спрятавшись с грузом, попадите на корабль,\nи незаметно избавьтесь от доминита.", 350, false, NULL, 0, 35, "Доминит Акне пал от рук ваших рекрутов, не успев даже понять, что произошло.\nКоманда корабля побоялась драться с вашими людьми. Подав сигнал с помощью огненной стрелы, к кораблю подошли лодки с людьми из бюро, которые эвакуировали ваших рекрутов.\nБез главы пиратов-доминита, доминиты могут только мечтать о собственном флоте.", 1, 0 });
        storyMissionsList.push_back({ "Рим", "Изучить Корнелия", 16, "Мы знаем, что кто-то из сената собирается покуситься на Цезаря.\nВозможно, это пример золотой молодежи, военный полководец Корнелий Долабелла.\nСейчас он должен быть в своем дворце в центре Рима.\nМы не знаем, является ли он заговорщиком. В последнее время, к нему начало приходить большее количество\nнеизвестных писем. Пусть рекруты попробуют осмотреть его дом.", 300, false, NULL, 0, 42, "Осмотрев его дом, скрываясь от стражи дворца и самого Корнелия, мы узнали, что эти сообщения от нашего знакомого, магистра Ямы из Апамеи.\nИз этих писем, все, что мы смогли узнать, это только то, что Корнелий ведет тайную торговлю с нашим орденом из Апамеи.\nЗначит, заговорщик Брут.", 1, 1 });
        storyMissionsList.push_back({ "Рим", "Изучить Брута", 17, "Мы знаем, что кто-то из сената собирается покуситься на Цезаря.\nВозможно, это один из самых влиятельных сенаторов Рима, Юний Брут.\nВ последнее, к закату он перестает появляться на людях, к полудню он возвращается из ниоткуда, и продолжает заниматься своими делами.\nПроследите за Брутом, и узнайте, куда он исчезает.", 360, false, NULL, 0, 42, "Проследив за ним, мы узнали, что он собирает небольшую ложу из нескольких влиятельных людей Рима.\nОн крайне осторожно готовится к покушению на Цезаря.", 1, 1 });
        storyMissionsList.push_back({ "Рим", "Связаться с Брутом", 18, "Мы узнали, что Брут является заговорщиком.\nТайно подбросьте Бруту письмо, с предложением помощи от нашего ордена.\nИ когда он его прочтет, свяжитесь с ним лично.", 400, false, NULL, 0, 43, "Нам удалось лично связаться с Брутом. Он собирается убить Цезаря перед всем сенатом и восстановить Римскую республику.\nОн просит нас об одном услуге...", 1, 0 });
        storyMissionsList.push_back({ "Рим", "Последняя подготовка", 19, "Мы должны связаться с максимально приближенными к Бруту правителями регионов,\nполководцами и прочими высокими чинами.\nБрут собирается провести не просто покушение, а переворот.\nОн нам дал большой список его приближенных, придется подключить несколько разных бюро для выполнения работы.\nВаши рекруты свяжутся с полководцами в Риме.", 400, false, NULL, 0, 44, "Теперь Рим готов к смене строя.", 1, 1 });
        storyMissionsList.push_back({ "Рим", "Убить Гидру", 20, "\nНаставник!\nВсе готово к смене власти. Доминиты при смерти своего главного лидера ослабеют и долго будут искать средства\nдля восстановления.\nПокушение должно свершиться в Капитолии, мы должны обеспечить безопасность сенату после покушения.\n\nВНИМАНИЕ, ПОСЛЕ ПРОХОЖДЕНИЯ ЭТОЙ МИССИИ, ВЕРНУТЬСЯ К ИГРЕ БУДЕТ НЕВОЗМОЖНО\n", 300, false, NULL, 0, 45, "Ты не должен это видеть.", 1, 1 });
    }

    void storyMissions(int typeOfMission, string missionName) {
        int region = int(typeOfMission * 1 / 10);
        int missionNumber = typeOfMission - region * 10;
        missionNumber++;
        if (region == 1) {
            completedStoryMissionsInAtheens++;
        }
        if (region == 2) {
            completedStoryMissionsInApamea++;
        }
        if (region == 3) {
            completedStoryMissionsInAlex++;
        }
        if (region == 4) {
            completedStoryMissionsInRoma++;
        }
        for (Levels lvl : storyMissionsList) {
            if (lvl.typeOfMission == region*10 + missionNumber) {
                missionList.push_back(lvl);
                notifications.push_back(lvl.regionName + ": Новая миссия: " + lvl.missionName);

            }
        }
        for (size_t i = 0; i < missionList.size(); i++) {
            if (missionList.at(i).typeOfMission == typeOfMission) {
                missionList.erase(missionList.begin() + i);
                i--;
            }
        }

        if (typeOfMission == 13) {
            missionList.push_back({ "Афины", "Поиск рекрутов 5", 6, "Работы много, сомневаюсь что нескольких человек хватит для решения стольких проблем. Отправьте своих людей на поиск новых добровольцев.", 60, false, NULL, 0, 1, "Было много кандидатов, надеюсь этот вас не подведет.", 0, 0 });
            notifications.push_back("Наставник.\nМеня зовут Ойзис, магистр ордена, и единственный спасенный из тюрьмы Винкула. Еще раз благодарю ваших людей за спасение.\n2 месяца назад, во время исследования личности одного из членов ордена Domini Palatinus: известного как Акипитер,\nмы завербовали одного добровольца.\nЕсли говорить кратко, то он нас предал.\nВо время одного из контрактов, он так и не вернулся, и спустя несколько дней, на наше бюро напали доминиты.\nНесколько ветеранов нашего ордена погибли сразу, остальных несколько недель допрашивали.\nОдин из тех кто нас допрашивал, был наш молодой рекрут.\nНаше исследование остановилось на последней попытке установить личность этого члена ордена,\nданные я передал твоему смотрителю.\nЯ должен заново отстроить свой отряд и вернуть свою честь. Пожалуйста, закончи мое дело.");
            notifications.push_back({"Наставник!\nХочу напомнить, что существуют разные контракты и миссии для ваших рекрутов.\nПочти во всех миссиях и контрактах ваши рекруты используют либо свои боевые навыки, либо навыки скрытности.\nМожет быть что одни рекруты способны справится с контрактом лучше чем другие ваши рекруты.\nЧитайте описании контрактов и миссий, чтобы понять кого вы захотите отправлять."});
        }
        else if (typeOfMission == 16) {
            completedMasks++;
            notifications.push_back("Наставник!\nОрден Domini Palatinus закончил свое существование в Афинах, наши дела в Афинах закончились.\nПредлагаю распростронить влияние ордена в Египет, и в восточные земли, в Апамею.\nНовые контракты, наставник.");
            missionList.push_back({ "Апамея", "Обследовать забытые императором края", 8, "Апамея - самая восточная часть Римской империи. Мегаполис среди холмов и песка.\nКогда то она была частью Македонии, но по наследству перешла Риму.\nИмперия совсем недавно перестала следить за Апамеей, и из-за этого вся территория находится под властью доминитов.\nНаши братья ушли из города с приходом Римской империи в эти края.\nОтправьте своих людей в город, чтобы они обследовали обстановку.", 80, false, NULL, 0, 21, "Обследовав обстановку в городе, рекруты узнали об одном гражданской войне и зачинщику этой войны, революционере Амат.\nКак известно, он не связан с орденами или тайными культами.\nОн создал небольшую армию из новобранцев и добровольцев набранных из бедных районов Апамеи.\n Борется он за свободу юга, и свободу от империи.\nДопрашивать важных личностей ваши рекруты умеют, как насчет вербовать их на нашу сторону? Предложим ему помощь.", 0, 0 });
            missionList.push_back({ "Александрия", "Связаться с местным бюро", 10, "Наставник!\nНедавно весь Египет перешел во влась Римский империи. Теперь, Египтом править сента Рима, и местный правитель Клеопатра.\nМестное бюро сначала сопротивлялось, но после власти Птолемеев, пришли к выводу что жителям будет выгодней жить под империей. Пока что.\nНедавно из Египта стали приходить письма об появлении доминитов. Свяжитесь с бюро, чтобы обследовать обстановку.", 30, false, NULL, 0, 31, "Связавшись с бюро, мы узнали: Клеопатра сотрудничает с местным бюро, совместными силами они борятся с остатками власти Птолемеев. И удалось узнать что в городе есть штаб доминитов, местоположение которого неизвестно.", 0, 0 });
        }
        else if (typeOfMission == 21) {
            missionList.push_back({ "Апамея", "Поиск рекуртов 6", 10, "Новый регион, больше работы. Найдите еще одного помощника.", 80, false, NULL, 0, 1, "Было много кандидатов, надеюсь этот вас не подведет.", 0, 0 });
            missionList.push_back({ "Апамея", "Поиск работы", 12, "Регион, с маленькой гражданской войной, отсутствием орденов, с несколькими солдатами империи на район.\nДа это же золотая жила, наставник!", 40, false, NULL, 0, 2, "Ваши рекруты знают чем заняться.", 0, 0 });
        }
        else if (typeOfMission == 26) {
            completedMasks++;
            if (completedMasks == 3) {
                notifications.push_back("Наставник!\nВаши рекруты успели поучавствовать в жизни империи, как никто другой. Благодаря вам, и силам ордена, мы смогли установить личность главы доминитов.\nГидра. Юлий Цезарь. Император и правитель Рима, который помогает развитию ордена доминитов.\nВ капитолии волнения. Назревает бунт против Цезаря.\nНаставник, отправляйте своих людей в Рим. Покончим с орденом.");
                missionList.push_back({ "Рим", "Найти заговорщиков", 20, "Наставник!\nКак я писал в письме, главой ордена доминитов, является Цезарь. Гидра.\nПо риму ходят слухи о заговоре, кто-то собирается покусится на диктатора.\nОтправьте своих людей в рим, чтобы они получили информацию о текущей обстановке в Риме.", 50, false, NULL, 0, 41, "Наставник!\nМы знаем что кто то из сентата собирается совершить покушение на диктатора, перед его отъездом из Рима.\nЛибо это Брют, практически сын Цезаря. Либо это Корнелий Долабелла, человек крайне не любящий Цезаря.\nСвяжитесь с одним из них, и помогите с покушением.", 1, 1 });
            }
        }
        else if (typeOfMission == 31) {
            missionList.push_back({ "Александрия", "Поиск рекрутов 7", 15, "Новый мегаполис, больше работы. Найдите еще одного помощника.", 60, false, NULL, 0, 1, "Было много кандидатов, надеюсь этот вас не подведет.", 0, 0 });
            missionList.push_back({ "Александрия", "Поиск работы", 12, "В городе, местные власти лояльны к работе нашего ордена.\nЗначит, если браться за работу, то только за ту которая не борется с властью.", 45, false, NULL, 0, 2, "Ваши рекруты знают чем заняться.", 0, 0 });
        }
        else if (typeOfMission == 35) {
            completedMasks++;
            if (completedMasks == 3) {
                notifications.push_back("Наставник!\nВаши рекруты успели поучавствовать в жизни империи, как никто другой. Благодаря вам, и силам ордена, мы смогли установить личность главы доминитов.\nГидра. Юлий Цезарь. Император и правитель Рима, который помогает развитию ордена доминитов.\nВ капитолии волнения. Назревает бунт против Цезаря.\nНаставник, отправляйте своих людей в Рим. Покончим с орденом.");
                missionList.push_back({ "Рим", "Найти заговорщиков", 20, "Наставник!\nКак я писал в письме, главой ордена доминитов, является Цезарь. Гидра.\nПо риму ходят слухи о заговоре, кто-то собирается покусится на диктатора.\nОтправьте своих людей в рим, чтобы они получили информацию о текущей обстановке в Риме.", 50, false, NULL, 0, 41, "Наставник!\nМы знаем что кто то из сентата собирается совершить покушение на диктатора, перед его отъездом из Рима.\nЛибо это Брют, практически сын Цезаря. Либо это Корнелий Долабелла, человек крайне не любящий Цезаря.\nСвяжитесь с одним из них, и и помогите с покушением.", 1, 1 });
            }
        }
        else if (typeOfMission == 41) {
            casualMission("Рим");
        }
        else if (typeOfMission == 45) {
            completedMasks++;
            system("cls");
            cout << "Наставник!\nБрют выполнил свое желание. Глава доминитов, Цезарь, мертв.\nТеперь Римом будет править сенат, власть над регионами вернется их правителям, новым или старым.\nДоминиты какое то время буду скрываться, но без поддержки сената, надеется им будет не на что.\nВаши рекруты стали главными борцами ордена.\nОни разойдутся по свету, будут следить за порядком, и следить за развитием ордена.\nВы же наставник, думаю заслужили покой. Думаю, вы найдете чем заняться.\nЯ же продолжу помогать другим наставником. Более молодым.\nДо связи, наставник.\n\nСПАСИБО ЗА ИГРУ\n\n";
            cout << "ПРОГРЕСС ЗА ИГРУ" << endl << endl;
            cout << "---Общие показатели---" << endl << endl;
            cout << "Выполнено всего миссий: " << completedMissionCount << endl << endl;
            cout << "Выполнено миссий в Афинах: " << completedMissionsInAtheens << endl;
            cout << "Выполнено миссий в Александрии: " << completedMissionsInAlex << endl;
            cout << "Выполнено миссий в Апамеи: " << completedMissionsInApamea << endl;
            cout << "Выполнено миссий в Риме: " << completedMissionsInRoma << endl;
            cout << "Провалено миссий: " << failedMissionCount << endl << endl;
            cout << "Завербовано рекрутов: " << rekrutCount << endl;
            cout << "Погибло рекрутов: " << rekrutDeathCount << endl << endl;
            cout << "---Сюжетные показатели---" << endl << endl;
            cout << "Выполнено сюжетных миссий в Афинах: " << completedStoryMissionsInAtheens << endl;
            cout << "Выполнено сюжетных миссий в Александрии: " << completedStoryMissionsInAlex << endl;
            cout << "Выполнено сюжетных миссий в Апамеи: " << completedStoryMissionsInApamea << endl;
            cout << "Выполнено сюжетных миссий в Риме: " << completedStoryMissionsInRoma << endl;
            cout << "Убито доминитов: " << completedMasks << endl << endl;
            while (true) {};
        }
        if (typeOfMission == 22) {
            missionList.push_back({ "Апамея", "Поиск рекрутов 8", 13, "Мегаполис охватонной войной и голодом, побуждает некоторых людей на изменения.\nМожет, найдете себе маленьких революционеров?", 60, false, NULL, 0, 1, "Было много кандидатов, надеюсь, что этот вас не подведет.", 0, 0 });
        }
        if (typeOfMission == 23) {
            missionList.push_back({ "Апамея", "Поиск рекрутов 9", 16, "Мегаполис охватонной войной и голодом, побуждает некоторых людей на изменения.\nМожет, найдете себе маленьких революционеров?",60, false, NULL, 0, 1, "Было много кандидатов, надеюсь, что этот вас не подведет.", 0, 0 });
        }
        if (typeOfMission == 25) {
            missionList.push_back({ "Апамея", "Поиск рекрутов 10", 16, "Мегаполис охватонной войной и голодом, побуждает некоторых людей на изменения.\nМожет, найдете себе маленьких революционеров?",60, false, NULL, 0, 1, "Было много кандидатов, надеюсь, что этот вас не подведет.", 0, 0 });
        }
        if (typeOfMission == 31) {
            missionList.push_back({ "Александрия", "Поиск рекрутов 11", 13, "Новый мегаполис, больше работы. Найдите еще одного помощника.", 60, false, NULL, 0, 1, "Было много кандидатов, надеюсь, что этот вас не подведет.", 0, 0 });
        }
        if (typeOfMission == 31) {
            missionList.push_back({ "Александрия", "Поиск рекрутов 12", 15, "Новый мегаполис, больше работы. Найдите еще одного помощника.", 60, false, NULL, 0, 1, "Было много кандидатов, надеюсь, что этот вас не подведет.", 0, 0 });
        }
        if (typeOfMission == 33) {
            missionList.push_back({ "Александрия", "Поиск рекрутов 13", 13, "Новый мегаполис, больше работы. Найдите еще одного помощника.", 60, false, NULL, 0, 1, "Было много кандидатов, надеюсь, что этот вас не подведет.", 0, 0 });
        }
        if (typeOfMission == 35) {
            missionList.push_back({ "Александрия", "Поиск рекрутов 14", 15, "Новый мегаполис, больше работы. Найдите еще одного помощника.", 60, false, NULL, 0, 1, "Было много кандидатов, надеюсь, что этот вас не подведет.", 0, 0 });
        }
    }
};

Levels lvls;

struct Menu {
    void loadSaves() {
        system("cls");
        cout << "Введите адрес файла: ";
        string address;
        cin >> address;
        for (int i = 0; i < address.size(); i++)
        {
            if (address[i] == '\\')
            {
                address.replace(i, 1, "/");
            }
            if (address[i] == '"')
            {
                address.replace(i, 1, "");
            }
        }
        ifstream in(address);

        if (!in.is_open()) {
            cout << "Не удалось открыть файл по адресу: " + address << endl << endl << "Попробуйте еще раз, или нажмите ESC для новой игры.";
            char t = _getch();
            if (t == 27) {
                lvls.newGame();
                libera.newGame();
                in.close();
                system("cls");
                return;
            }
            loadSaves();
        }
        in.close();
        libera.readFromFile(address);
        lvls.readFromFile(address);
    }

    void printNotifications() {
        char pressed = 'q';
        if (notifications.size() == 0) {
            cout << "УВЕДОМЛЕНИЯ" << endl << endl;
            cout << "Уведомлений нет." << endl;
            _getch();
            return;
        }
        else {
            for (int i = 0; i < notifications.size(); i++) {
                cout << "УВЕДОМЛЕНИЯ" << endl << endl;
                cout << "Уведомление " << i + 1 << "/" << notifications.size() << ":" << endl;
                cout << notifications.at(i) << endl;
                pressed = _getch();
                if ((pressed == 27)&&(i!=0)) {
                    i-=2;
                }
                system("cls");
            }
            notifications.clear();
        }
    }

    void saveSaves() {
        system("cls");
        vector<string> options = { "Ввести путь файла для сохранения", "Сохранить в загрузки"};
        int counter = 1, chosen_option = counter;
        while (true) {
            system("cls");
            for (size_t i = 0; i < options.size(); ++i)
            {
                if ((i + 1) == counter) {
                    cout << ">> " << options[i];
                    cout << endl;
                }
                else {
                    cout << options[i];
                    cout << endl;
                }
            }
            char pressed = _getch();
            if (pressed == 27) {
                return;
            }
            if ((pressed == 'w' || pressed == 'W' || pressed == 'ц' || pressed == 'Ц' || pressed == 72) && counter != 1)
                counter--;
            if ((pressed == 's' || pressed == 'S' || pressed == 'ы' || pressed == 'Ы' || pressed == 80) && counter != options.size())
                counter++;
            if (pressed == '\r' || pressed == '\n') {
                chosen_option = counter;
                system("cls");

                switch (chosen_option)
                {

                case 1:
                {
                    system("cls");
                    cout << "Введите адрес созданного файла в формате .txt и с кодировкой ANSII (иначе считывание данных будет невозможно): ";
                    string address;
                    cin >> address;
                    for (int i = 0; i < address.size(); i++)
                    {
                        if (address[i] == '\\')
                        {
                            address.replace(i, 1, "/");
                        }
                        if (address[i] == '"')
                        {
                            address.replace(i, 1, "");
                        }
                    }
                    ifstream in(address);

                    if (!in.is_open()) {
                        cout << "Не удалось открыть файл по адресу: " + address << endl << endl << "Попробуйте еще раз, или нажмите ESC для отмены.";
                        char t = _getch();
                        if (t == 27) {
                            system("cls");
                            break;
                        }
                    }

                    libera.writeToFile(address);
                    lvls.writeToFile(address);
                    cout << endl << "Прогресс сохранен.";
                    _getch();

                    in.close();
                    break;
                }
                case 2:
                {
                    autoDownloadSave();
                    break;
                }
                }
            }
        }
    }

    void autoDownloadSave() {
        system("cls");
        char username[256];
        DWORD usernameLen = sizeof(username);
        GetUserNameA(username, &usernameLen);

        string filePath = "C:\\Users\\";
        filePath += username;
        filePath += "\\Downloads\\save.txt";

        ofstream file(filePath, ios::out | ios::binary);

        if (file.is_open()) {
            system("cls");
            cout << "Файл по пути: \"" << filePath << "\" успешно создан." << endl;
            libera.writeToFile(filePath);
            lvls.writeToFile(filePath);
            cout << "Данные сохранены.";
            _getch();
            return;
            file.close();
        }
        else {
            cout << "Ошибка при создании файла \"" << filePath << "\"!" << endl;
        }
    }

    void chooseGame() {
        int counter = 1, chosen_option = counter;
        vector<string> options = { "Начать новую игру", "Загрузить сохранения" };
        while (true)
        {
            system("cls");
            cout << "Manere Contracts" << endl << endl;
            for (size_t i = 0; i < options.size(); ++i)
            {
                if ((i + 1) == counter) {
                    cout << ">> " << options[i] << endl;
                }
                else {
                    cout << options[i] << endl;
                }
            }
            char pressed = _getch();
            if ((pressed == 'w' || pressed == 'W' || pressed == 'ц' || pressed == 'Ц' || pressed == 72) && counter != 1)
                counter--;
            if ((pressed == 's' || pressed == 'S' || pressed == 'ы' || pressed == 'Ы' || pressed == 80) && counter != options.size())
                counter++;
            if (pressed == '\r' || pressed == '\n') {
                chosen_option = counter;
                system("cls");

                switch (chosen_option)
                {

                case 1:
                {
                    lvls.newGame();
                    libera.newGame();
                    return;
                    break;
                }
                case 2:
                {
                    loadSaves();
                    return;
                    break;
                }
                }
            }
        }

    }

    void printProgress() {
        cout << "ПРОГРЕСС" << endl << endl;
        cout << "---Общие показатели---" << endl << endl;
        cout << "Выполнено всего миссий: " << completedMissionCount << endl << endl;
        cout << "Выполнено контрактов в " << (completedMissionsInAtheens > 0 ? "Афинах: " : "??: ") << completedMissionsInAtheens << endl;
        cout << "Выполнено контрактов в " << (completedMissionsInAlex > 0 ? "Александрии: " : "??: ") << completedMissionsInAlex << endl;
        cout << "Выполнено контрактов в " << (completedMissionsInApamea > 0 ? "Апамеи: " : "??: ") << completedMissionsInApamea << endl;
        cout << "Выполнено контрактов в " << (completedMissionsInRoma > 0 ? "Центральном Риме: " : "??: ") << completedMissionsInRoma << endl;
        cout << "Провалено заданий: " << failedMissionCount << endl << endl;
        cout << "Завербовано рекрутов: " << rekrutCount << endl;
        cout << "Погибло рекрутов: " << rekrutDeathCount << endl << endl;
        cout << "---Сюжетные показатели---" << endl << endl;
        cout << "Выполнено сюжетных миссий в " << (completedStoryMissionsInAtheens > 0 ? "Афинах: " : "??: ") << completedStoryMissionsInAtheens << endl;
        cout << "Выполнено сюжетных миссий в " << (completedStoryMissionsInAlex > 0 ? "Александрии: " : "??: ") << completedStoryMissionsInAlex << endl;
        cout << "Выполнено сюжетных миссий в " << (completedStoryMissionsInApamea > 0 ? "Апамеи: " : "??: ") << completedStoryMissionsInApamea << endl;
        cout << "Выполнено сюжетных миссий в " << (completedStoryMissionsInRoma > 0 ? "Центральном Риме: " : "??: ") << completedStoryMissionsInRoma << endl;
        cout << "Убито доминитов: " << completedMasks << endl << endl;
    }

    void options() {
        vector<string> options = { "Выбрать файл для автосохранения", "Вкл/Выкл автосохранения"};
        int counter = 1, chosen_option = counter;
        while (true) {
            cout << "НАСТРОЙКИ" << endl << endl;
            cout << "Файл для автосохранения: " << (autoSavesAddress.size() > 0 ? autoSavesAddress : "[НЕТ ФАЙЛА ДЛЯ СОХРАНЕНИЯ]") << endl;
            cout << "Автосохранения: " << (isAutoSaves ? "включены. " : "выключены. ") << endl << endl;
            for (size_t i = 0; i < options.size(); ++i)
            {
                if ((i + 1) == counter) {
                    cout << ">> " << options[i];
                    cout << endl;
                }
                else {
                    cout << options[i];
                    cout << endl;
                }
            }
            char pressed = _getch();
            system("cls");
            if (pressed == 27) {
                return;
            }
            if ((pressed == 'w' || pressed == 'W' || pressed == 'ц' || pressed == 'Ц' || pressed == 72) && counter != 1)
                counter--;
            if ((pressed == 's' || pressed == 'S' || pressed == 'ы' || pressed == 'Ы' || pressed == 80) && counter != options.size())
                counter++;
            if (pressed == '\r' || pressed == '\n') {
                chosen_option = counter;
                system("cls");

                switch (chosen_option)
                {

                case 1:
                {
                    while (true) {
                        system("cls");
                        cout << "Введите адрес созданного файла в формате .txt и с кодировкой ANSII (иначе считывание данных будет невозможно): ";
                        string address;
                        cin >> address;
                        for (int i = 0; i < address.size(); i++)
                        {
                            if (address[i] == '\\')
                            {
                                address.replace(i, 1, "/");
                            }
                            if (address[i] == '"')
                            {
                                address.replace(i, 1, "");
                            }
                        }
                        ifstream in(address);

                        if (!in.is_open()) {
                            system("cls");
                            cout << "Не удалось открыть файл по адресу: " + address << endl << endl << "Попробуйте еще раз, или нажмите ESC для отмены.";
                            char t = _getch();
                            if (t == 27) {
                                return;
                            }
                        }
                        else {
                            autoSavesAddress = address;
                            cout << "Файл сохранен.";
                            _getch();
                            return;
                        }
                    }
                    break;
                }
                case 2:
                {
                    while (true) {
                        system("cls");
                        cout << "Автосохранения: " << (isAutoSaves ? "включены. " : "выключены. ") << endl;
                        if (isAutoSaves == false) {
                            cout << "Включить автосохранения?" << endl << endl;
                            cout << "ENTER - Да" << endl;
                            cout << "ESC - Нет" << endl << endl;
                            pressed = _getch();
                            if (pressed == '\r' || pressed == '\n') {
                                isAutoSaves = true;
                                cout << "Сохранения теперь будут сохраняться в: " << (autoSavesAddress.size() > 0 ? autoSavesAddress : "[НЕТ ФАЙЛА ДЛЯ СОХРАНЕНИЯ]") << endl;
                                _getch();
                            }
                            if (pressed == 27) {
                                return;
                            }
                            system("cls");
                        }
                        else {
                            cout << "Выключить автосохранения?" << endl << endl;
                            cout << "ENTER - Да" << endl;
                            cout << "ESC - Нет" << endl;
                            pressed = _getch();
                            if (pressed == '\r' || pressed == '\n') {
                                isAutoSaves = false;
                                cout << "Автосохранения выключены.";
                                _getch();
                                return;
                            }
                            if (pressed == 27) {
                                return;
                            }
                            system("cls");
                        }
                        break;
                    }
                }
                }
            }
        }
    }

    void gameOver() {
        system("cls");
        notifications.clear();
        lvls.missionList.clear();
        libera.mercs.clear();
        vector<string> options = { "Начать новую игру","Загрузить сохранения" };
        int counter = 1, chosen_option = counter;

        while (true) {
            cout << "Наставник!\nОстаток ваших людей погиб на последней вылозке.\nНа этой ноте кончается жизнь вашего отряда, больше людей мы вам пока достать не можем, а вербовать людей некому.\nЯ боюсь, что это конец." << endl << endl;
            printProgress();
            for (size_t i = 0; i < options.size(); ++i)
            {
                if ((i + 1) == counter) {
                    cout << ">> " << options[i];
                    cout << endl;
                }
                else {
                    cout << options[i];
                    cout << endl;
                }

            }
            char pressed = _getch();
            system("cls");
            if ((pressed == 'w' || pressed == 'W' || pressed == 'ц' || pressed == 'Ц' || pressed == 72) && counter != 1)
                counter--;
            if ((pressed == 's' || pressed == 'S' || pressed == 'ы' || pressed == 'Ы' || pressed == 80) && counter != options.size())
                counter++;
            if (pressed == '\r' || pressed == '\n') {
                chosen_option = counter;
                system("cls");

                switch (chosen_option)
                {

                case 1:
                {
                    lvls.newGame();
                    libera.newGame();
                    system("cls");
                    return;
                    break;
                }
                case 2:
                {
                    loadSaves();
                    break;
                }
                }
            }
        }
    }
};

int main()
{
    system("chcp 1251"); system("cls"); srand(time(0));
    Menu menu;
    menu.chooseGame();
    lvls.pushStoryMissions();
    int counter = 1, chosen_option = counter;
    vector<string> options = {"Рекруты", "Регионы", "Уведомления", "Прогресс", "Сохранить игру", "Настройки"};
    while (true)
    {
        if (libera.mercs.size() == 0) {
            menu.gameOver();
        }
        system("cls");
        lvls.levelsStatusChecker();
        if (isAutoSaves == true) {
            libera.writeToFile(autoSavesAddress);
            lvls.writeToFile(autoSavesAddress);
        }
        for (size_t i = 0; i < options.size(); i++)
        {
            if ((i == 4)) {
                cout << endl;
            }
            if ((i + 1) == counter) {
                cout << ">> " << options[i];
                if ((options.at(i) == "Уведомления") && (notifications.size() != 0)) {
                    cout << " (" << notifications.size() << ")";
                }
                cout << endl;
            }
            else {
                cout << options[i];
                if ((options.at(i) == "Уведомления") && (notifications.size() != 0)) {
                    cout << " (" << notifications.size() << ")";
                }
                cout << endl;
            }
        }
        char pressed = _getch();
        if ((pressed == 'w' || pressed == 'W' || pressed == 'ц' || pressed == 'Ц' || pressed == 72 ) && counter != 1)
            counter--;
        if ((pressed == 's' || pressed == 'S' || pressed == 'ы' || pressed == 'Ы' || pressed == 80 ) && counter != options.size())
            counter++;
        if (pressed == '\r' || pressed == '\n') {
            chosen_option = counter;
            system("cls");

            switch (chosen_option)
            {

            case 1:
            {
                libera.printMercs();
                break;
            }
            case 2:
            {
                lvls.chooseRegion();
                break;
            }
            case 3:
            {
                menu.printNotifications();
                break;
            }
            case 4:
            {
                system("cls");
                menu.printProgress();
                _getch();
                break;
            }
            case 5:
            {
                menu.saveSaves();
                break;
            }
            case 6:
            {
                menu.options();
                break;
            }
            }
        }
    }
}

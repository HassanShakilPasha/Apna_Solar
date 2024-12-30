#include <iostream>
#include <fstream>
#include <string>
#include <thread>
#include <chrono>
#include<iomanip>
#include <filesystem>
using namespace std;
namespace fs = std::filesystem;
struct customers
{
    char name[50], address[100];
    string cnic, phone, platescompany, invertercompany, systemtype,batterytype="None";
    int age, housesize, noOfRooms, noOfApp = 0, totalwatts = 0, platesize, kitniplates, peakload = 0, requiredwatts = 0,batterysize, numberofbatteries;
    float costofplates, costofinverter, installationcost, costofframes, additionalcost, inverterrating,costofbattery=0,labourcost;
    long long int totalcost = 0;

};

bool fileexists(string& filename)
{
    ifstream file(filename);
    return file.good();
}
bool validphonenumber(const string& phoneNumber)
{
    // Check if the length is exactly 11 and first two are 0 and 3
    if (phoneNumber.length() != 11 || phoneNumber[0] != '0' || phoneNumber[1] != '3') {
        return false;
    }
    if (phoneNumber[0] != '0') return false;

    // Check if all characters are digits
    for (char ch : phoneNumber) {
        if (ch < '0' || ch > '9') {
            return false;
        }
    }
}
bool validcnic(string& cnic) {
    // Check if the length is exactly 13
    if (cnic.length() != 13 || cnic[0] < '1' || cnic[0]>'5') {
        return false;
    }

    // Check if all characters are digits
    for (char ch : cnic) {
        if (ch < '0' || ch > '9') {
            return false;
        }
    }
    return true;
}
void delaykaro(int waqt) {
    this_thread::sleep_for(chrono::seconds(waqt));
}
//DECLARING CUSTOMERS HERE AND THEIR RESPECTIVE NUMBER i
customers customer[15];
int i = 0;
int getivalue()
{
    ifstream ifileread("ivalue.txt");
    ifileread >> i;
    ifileread.close();
    i++;
    ofstream ifilewrite("ivalue.txt");
    ifilewrite << i;
    ifilewrite.close();
    return i;
}
void viewallfiles(const string& directory)
{
    // Reads All Files In the Given Directory
    for (const auto& entry : fs::directory_iterator(directory))
    {
        string filename = entry.path().filename().string();

        // Filters cnic files only
        if (entry.path().extension() == ".txt" && filename.size() == 17 && isdigit(filename[0]))
        {

            ifstream file(entry.path());
            if (file.is_open())
            {
                string line;
                while (getline(file, line))
                {
                    cout << line << endl;
                }
                file.close();
            }
            else
            {
                cerr << "Failed to open file: " << filename << endl;
            }
        }
        delaykaro(3);
    }
}
void platescompanyinfo(string companies[], int sizes[], int price[], int n1, int n2, int index = 0)
{
    if (index >= n1 && index >= n2)
        return;
    cout << "\n\nOPTION # " << index + 1;
    cout << "\nName: " << companies[index] << endl;
    if (index == 0 || index == 1)
        cout << "Company: American" << endl;
    else if (index == 2 || index == 3)
        cout << "Company: Chinese" << endl;
    else
        cout << "Company: Canadian" << endl;
    cout << "Sizes Available (Watts): ";
    for (int i = 0; i < n2; i++)
        cout << i + 1 << ") " << sizes[i] << "W ";
    cout << "\nPrice per Watt: ";
    if (index == 0 || index == 1)
        cout << price[2] << " Rupees" << endl
        << "This platescompany stands as the best solar plates provider and most efficient. It is the perfect choice to take utilize sunlight at its best. \n";

    else if (index == 2 || index == 3)
        cout << price[0] << " Rupees" << endl
        << "This platescompany is most commonly used in residential areas and an economic choice for customers with a specific budget. \n";
    else
        cout << price[1] << " Rupees" << endl
        << "This platescompany is a very popular solar plates provider with better efficiency than the Chinese providers. \n";
    delaykaro(2);
    platescompanyinfo(companies, sizes, price, n1, n2, index + 1);
}
void invertercompanyinfo(string invertercompanies[], int size)
{
    for (int i = 0; i < size; i++)
    {
        cout << "\n\nOPTION # " << i + 1 << ") " << invertercompanies[i] << endl;
        if (i == 0)
            cout << "Company: German" << endl;
        else if (i == 2 || i == 3)
            cout << "Company: Chinese" << endl;
        else
            cout << "Company: Austrailian" << endl;
        delaykaro(2);
    }
}
void batteryinfo(string battery[], int size)
{
    for (int i = 0; i < size; i++)
    {
        cout << "\n\nOPTION # " << i + 1 << ") " << battery[i] << endl;
        if (i == 0) {
            cout << "Type: Water Resistant Battery" << endl;
            cout << "Volts: 12V" << endl;
            cout << "Sizes:\n1) 100 Ampere for 20,000 Rs\n1) 200 Ampere for 30,000 Rs\n";
            cout << "100 A Battery Stores 12 units of Electrcity and 200 A Battery stores 24 Units of Electricity\n";
            cout << "These Batteries are good but do not last for a long time, they corrode with time and need to be changed after some years.\n";
        }
        else if (i == 1) {
            cout << "Type: Dry Battery" << endl;
            cout << "Volts: 48V" << endl;
            cout << "Sizes:\n1) 100 Ampere for 300,000Rs\n2) 200 Ampere for 500,000 Rs\n";
            cout << "100 A Battery Stores 24 units of Electrcity and 200 A Battery stores 48 Units of Electricity\n";
            cout << "These Batteries are excellent to use and last a very long time. The Quality is Superb. They come with a garuntee. That's why They're costly.\n ";
        }
        else {
            cout << "Type: Dry Battery" << endl;
            cout << "Volts: 48V" << endl;
            cout << "Sizes:\n1) 100 Ampere for 150,000Rs\n2) 200 Ampere for 250,000 Rs\n";
            cout << "100 A Battery Stores 24 units of Electrcity and 200 A Battery stores 48 Units of Electricity\n";
            cout << "These Batteries last the longest but are less efficient than Lithium Ion Batteries. They are cost effective compared to Lithium ion and Excellent alternative to Lead Acid Battery\n";
        }
        delaykaro(2);
    }
}

void displaysize(int arr[], int size) //BASICALLY DISPLAY FOR INT ARRAY
{
    for (int i = 0; i < size; i++)
        cout << i + 1 << ") " << arr[i] << endl;
}
void displaymenu(string arr[], int size) // BASICALLY DISPLAY FOR STRING ARRAY
{
    for (int i = 0; i < size; i++)
        cout << "OPTION " << i + 1 << ") " << arr[i] << endl;
}
int numberofplates(int totalwatts, int platesize)
{
    int productiontime = 6; // hours
    float n = float(totalwatts) / (platesize * productiontime);
    int num = totalwatts / (platesize * productiontime);
    if (num < n)
        return num + 1;
    else
        return num;
}
long long int costofplates(int platesnumber, int size, string platescompany)
{
    if (platescompany == "Sunpower" || platescompany == "First Solar")
        return platesnumber * size * 30;
    else if (platescompany == "Longi" || platescompany == "Jinko")
        return platesnumber * size * 28;
    else if (platescompany == "Canadian Solar")
        return platesnumber * size * 29;
}
float costoflabour(int size, int numberofplates) {
    return (6 * size * numberofplates);
}

// <FUNCTIONS USED IN UPDATING>
string geticustomer(string& filename)
{ // TO EXTRACT SELECTED SIZE OF PANELS FROM FILE
    string icustomer;
    fstream read(filename, ios::in);
    while (!(read.eof()))
    {
        getline(read, icustomer);
        if (icustomer.find("CUSTOMER ") == 0)
        {
            return icustomer.substr(9);
            break;
        }
    }
}
string getname(string& filename, int i)
{ // TO EXTRACT NAME FROM FILE
    string name;
    fstream read(filename, ios::in);
    while (!(read.eof()))
    {
        getline(read, name);
        if (name.find("Customer " + to_string(i) + " Name: ") == 0)
            return name.substr(17);
    }
}
string getphone(string& filename, int i)
{ // TO EXTRACT PHONE NUMBER FROM FILE
    string phone;
    fstream read(filename, ios::in);
    while (!(read.eof()))
    {
        getline(read, phone);
        if (phone.find("Customer " + to_string(i) + " Phone Number: ") == 0)
            return phone.substr(25);
    }
}
string getaddress(string& filename, int i)
{ // TO EXTRACT ADDRESS FROM FILE
    string address;
    fstream read(filename, ios::in);
    while (!(read.eof()))
    {
        getline(read, address);
        if (address.find("Customer " + to_string(i) + " House Address: ") == 0)
            return address.substr(26);
    }
}
string getage(string& filename, int i)
{ // TO EXTRACT Birthdate FROM FILE
    string age;
    fstream read(filename, ios::in);
    while (!(read.eof()))
    {
        getline(read, age);
        if (age.find("Customer " + to_string(i) + " Age: ") == 0)
            return age.substr(16);
    }
}
string getplatescompany(string& filename, int i)
{ // TO EXTRACT SELECTED platescompany FROM FILE
    string platescompany;
    fstream read(filename, ios::in);
    while (!(read.eof()))
    {
        getline(read, platescompany);
        if (platescompany.find("Customer " + to_string(i) + " Panels Company: ") == 0)
            return platescompany.substr(27);
    }
}
string getnoOfApp(string& filename, int i)
{ // // TO EXTRACT NUMBER OF APPLIANCES FROM FILE
    string noofapp;
    fstream read(filename, ios::in);
    while (!(read.eof()))
    {
        getline(read, noofapp);
        if (noofapp.find("Customer " + to_string(i) + " Number of Appliances: ") == 0)
            return noofapp.substr(33);
    }
}
string gettotalwatts(string& filename, int i)
{ // TO EXTRACT TOTAL ENERGY CONSUMPTION FROM FILE
    string totalwatts;
    fstream read(filename, ios::in);
    while (!(read.eof()))
    {
        getline(read, totalwatts);
        if (totalwatts.find("Customer " + to_string(i) + " Total Energy Consumption: ") == 0)
            return totalwatts.substr(37);
    }
}
string getplatesize(string& filename, int i)
{ // TO EXTRACT SELECTED SIZE OF PANELS FROM FILE
    string platesize;
    fstream read(filename, ios::in);
    while (!(read.eof()))
    {
        getline(read, platesize);
        if (platesize.find("Customer " + to_string(i) + " Selected Size of Plates: ") == 0)
            return platesize.substr(36);
    }
}
string getcostofplates(string& filename, int i)
{ // TO EXTRACT COST OF PANELS FROM FILE
    string costofplates;
    fstream read(filename, ios::in);
    while (!(read.eof()))
    {
        getline(read, costofplates);
        if (costofplates.find("Customer " + to_string(i) + " Cost of Plates: ") == 0)
            return costofplates.substr(27);
    }
}
string getcostofframes(string& filename, int i)
{ // TO EXTRACT COST OF PANELS FROM FILE
    string costofframes;
    fstream read(filename, ios::in);
    while (!(read.eof()))
    {
        getline(read, costofframes);
        if (costofframes.find("Customer " + to_string(i) + " Cost of Frames: ") == 0)
            return costofframes.substr(27);
    }
}
string getsystemtype(string& filename, int i)
{ // TO EXTRACT COST OF PANELS FROM FILE
    string systemtype;
    fstream read(filename, ios::in);
    while (!(read.eof()))
    {
        getline(read, systemtype);
        if (systemtype.find("Customer " + to_string(i) + " System Type: ") == 0)
            return systemtype.substr(24);
    }
}
string getnumberofbatteries(string& filename, int i)
{ // TO EXTRACT COST OF PANELS FROM FILE
    string batterynumber;
    fstream read(filename, ios::in);
    while (!(read.eof()))
    {
        getline(read, batterynumber);
        if (batterynumber.find("Customer " + to_string(i) + " Number of Batteries: ") == 0)
            return batterynumber.substr(32);
    }
}
string getbatterytype(string& filename, int i)
{ // TO EXTRACT COST OF PANELS FROM FILE
    string batterytype;
    fstream read(filename, ios::in);
    while (!(read.eof()))
    {
        getline(read, batterytype);
        if (batterytype.find("Customer " + to_string(i) + " Battery Type: ") == 0)
            return batterytype.substr(25);
    }
}
string getbatterysize(string& filename, int i)
{ // TO EXTRACT COST OF PANELS FROM FILE
    string batterysize;
    fstream read(filename, ios::in);
    while (!(read.eof()))
    {
        getline(read, batterysize);
        if (batterysize.find("Customer " + to_string(i) + " Size of Battery: ") == 0)
            return batterysize.substr(28);
    }
}
string getbatterycost(string& filename, int i)
{ // TO EXTRACT COST OF PANELS FROM FILE
    string batterycost;
    fstream read(filename, ios::in);
    while (!(read.eof()))
    {
        getline(read, batterycost);
        if (batterycost.find("Customer " + to_string(i) + " Cost of Batteries: ") == 0)
            return batterycost.substr(30);
    }
}
string getlabourcost(string& filename, int i)
{ // TO EXTRACT COST OF PANELS FROM FILE
    string labourcost;
    fstream read(filename, ios::in);
    while (!(read.eof()))
    {
        getline(read, labourcost);
        if (labourcost.find("Customer " + to_string(i) + " Cost of Labour: ") == 0)
            return labourcost.substr(27);
    }
}

string gettotalcost(string& filename, int i)
{ // TO EXTRACT TOTALCOST FROM FILE
    string totalcost;
    fstream read(filename, ios::in);
    while (!(read.eof()))
    {
        getline(read, totalcost);
        if (totalcost.find("Customer " + to_string(i) + " Total Cost: ") == 0)
            return totalcost.substr(23);
    }
}


void changename(string& filename, string& newname, int i)
{ // TO CHANGE NAME FROM FILE
    string name, content;
    fstream read(filename, ios::in);
    while (!(read.eof()))
    {
        getline(read, name);
        if (name.find("Customer " + to_string(i) + " Name: ") == 0)
        {
            name = "Customer " + to_string(i) + " Name: " + newname;
        }
        content += name + '\n';
    }
    read.close();
    fstream write(filename, ios::out);
    write << content;
    write.close();

    fstream masterwrite("Master_file.txt",ios::app);
    masterwrite << content;
    masterwrite.close();
}
void changephone(string& filename, string& newphone, int i)
{ // TO CHANGE PHONE NUMBER FROM FILE
    string phone, content;
    fstream read(filename, ios::in);
    while (!(read.eof())) // READING
    {
        getline(read, phone);
        if (phone.find("Customer " + to_string(i) + " Phone Number: ") == 0)
        {
            phone = "Customer " + to_string(i) + " Phone Number: " + newphone;
        }
        content += phone + '\n';
    }
    read.close();

    fstream write(filename, ios::out); // WRITING
    write << content;
    write.close();

    fstream masterwrite("Master_file.txt", ios::app); // WRITINF MASTERFILE
    masterwrite << content;
    masterwrite.close();
}
void changeaddress(string& filename, string& newaddress, int i)
{ // TO CHANGE ADDRESS FROM FILE
    string address, content;
    fstream read(filename, ios::in);
    while (!(read.eof()))
    {
        getline(read, address);
        if (address.find("Customer " + to_string(i) + " House Address: ") == 0)
        {
            address = "Customer " + to_string(i) + " House Address: " + newaddress;
        }
        content += address + '\n';
    }
    read.close();

    fstream write(filename, ios::out);
    write << content;
    write.close();

    fstream masterwrite("Master_file.txt", ios::app);
    masterwrite << content;
    masterwrite.close();
}
void changeage(string& filename, string& newBirthdate, int i)
{ // TO CHANGE Birthdate FROM FILE
    string Birthdate, content;
    fstream read(filename, ios::in);
    while (!(read.eof()))
    {
        getline(read, Birthdate);
        if (Birthdate.find("Customer " + to_string(i) + " Age: ") == 0)
        {
            Birthdate = "Customer " + to_string(i) + " Age: " + newBirthdate;
        }
        content += Birthdate + '\n';
    }
    read.close();

    fstream write(filename, ios::out);
    write << content;
    write.close();

    fstream masterwrite("Master_file.txt", ios::app);
    masterwrite << content;
    masterwrite.close();
}
void changenoofapp(string& filename, string& newnoofapp, int i)
{ // TO UPDATE NUMBER OF APPLIANCES FROM FILE
    string noofapp, content;
    fstream read(filename, ios::in);
    while (!(read.eof()))
    {
        getline(read, noofapp);
        if (noofapp.find("Customer " + to_string(i) + " Number of Appliances: ") == 0)
        {
            noofapp = "Customer " + to_string(i) + " Number of Appliances: " + newnoofapp;
        }
        content += noofapp + '\n';
    }
    read.close();

    fstream write(filename, ios::out);
    write << content;
    write.close();

    fstream masterwrite("Master_file.txt", ios::app);
    masterwrite << content;
    masterwrite.close();
}
void changetotalwatts(string& filename, string& newtotalwatts, int i)
{ // TO UPDATE TOTAL ENERGY CONSUMPTION FROM FILE
    string totalwatts, content;
    fstream read(filename, ios::in);
    while (!(read.eof()))
    {
        getline(read, totalwatts);
        if (totalwatts.find("Customer " + to_string(i) + " Total Energy Consumption: ") == 0)
        {
            totalwatts = "Customer " + to_string(i) + " Total Energy Consumption: " + newtotalwatts + "W";
        }
        content += totalwatts + '\n';
    }
    read.close();

    fstream write(filename, ios::out);
    write << content;
    write.close();

    fstream masterwrite("Master_file.txt", ios::app);
    masterwrite << content;
    masterwrite.close();
}
void changekitniplates(string& filename, string& newkitniplates, int i)
{ // TO UPDATE NUMBER OF PLATES FROM FILE
    string kitniplates, content;
    fstream read(filename, ios::in);
    while (!(read.eof()))
    {
        getline(read, kitniplates);
        if (kitniplates.find("Customer " + to_string(i) + " Number of Plates: ") == 0)
        {
            kitniplates = "Customer " + to_string(i) + " Number of Plates:  " + newkitniplates;
        }
        content += kitniplates + '\n';
    }
    read.close();

    fstream write(filename, ios::out);
    write << content;
    write.close();

    fstream masterwrite("Master_file.txt", ios::app);
    masterwrite << content;
    masterwrite.close();
}
void changeframes(string& filename, string& newframes, int i)
{ // TO UPDATE NUMBER OF FRAMES FROM FILE
    string numberofframes, content;
    fstream read(filename, ios::in);
    while (!(read.eof()))
    {
        getline(read, numberofframes);
        if (numberofframes.find("Customer " + to_string(i) + " Number of Frames: ") == 0)
        {
            numberofframes = "Customer " + to_string(i) + " Number of Frames: " + newframes;
        }
        content += numberofframes + '\n';
    }
    read.close();

    fstream write(filename, ios::out);
    write << content;
    write.close();

    fstream masterwrite("Master_file.txt", ios::app);
    masterwrite << content;
    masterwrite.close();
}
void changeframescost(string& filename, string& newframescost, int i)
{ // TO UPDATE NUMBER OF COST OF FRAMES FROM FILE
    string costofframes, content;
    fstream read(filename, ios::in);
    while (!(read.eof()))
    {
        getline(read, costofframes);
        if (costofframes.find("Customer " + to_string(i) + " Cost of Frames: ") == 0)
        {
            costofframes = "Customer " + to_string(i) + " Cost of Frames: " + newframescost;
        }
        content += costofframes + '\n';
    }
    read.close();

    fstream write(filename, ios::out);
    write << content;
    write.close();
    
    fstream masterwrite("Master_file.txt", ios::app);
    masterwrite << content;
    masterwrite.close();
}
void changecostofplates(string& filename, string& newcostofplates, int i)
{ // TO UPDATE COST OF PLATES FROM FILE
    string costofplates, content;
    fstream read(filename, ios::in);
    while (!(read.eof()))
    {
        getline(read, costofplates);
        if (costofplates.find("Customer " + to_string(i) + " Cost of Plates: ") == 0)
        {
            costofplates = "Customer " + to_string(i) + " Cost of Plates: " + newcostofplates;
        }
        content += costofplates + '\n';
    }
    read.close();

    fstream write(filename, ios::out);
    write << content;
    write.close();
    
    fstream masterwrite("Master_file.txt", ios::app);
    masterwrite << content;
    masterwrite.close();
}
void changebatterynumber(string& filename, string& newbatterynumber, int i)
{ // TO UPDATE NUMBER OF BATTERIES FROM FILE
    string batterynumber, content;
    fstream read(filename, ios::in);
    while (!(read.eof()))
    {
        getline(read, batterynumber);
        if (batterynumber.find("Customer " + to_string(i) + " Number of Batteries: ") == 0)
        {
            batterynumber = "Customer " + to_string(i) + " Number of Batteries: " + newbatterynumber;
        }
        content += batterynumber + '\n';
    }
    read.close();

    fstream write(filename, ios::out);
    write << content;
    write.close();
    
    fstream masterwrite("Master_file.txt", ios::app);
    masterwrite << content;
    masterwrite.close();
}
void changebatterycost(string& filename, string& newbatterycost, int i)
{ // TO UPDATE COST OF BATTERIES FROM FILE
    string batterycost, content;
    fstream read(filename, ios::in);
    while (!(read.eof()))
    {
        getline(read, batterycost);
        if (batterycost.find("Customer " + to_string(i) + " Cost of Batteries: ") == 0)
        {
            batterycost = "Customer " + to_string(i) + " Cost of Batteries: " + newbatterycost + "Rs";
        }
        content += batterycost + '\n';
    }
    read.close();

    fstream write(filename, ios::out);
    write << content;
    write.close();
    
    fstream masterwrite("Master_file.txt", ios::app);
    masterwrite << content;
    masterwrite.close();
}
void changelabourcost(string& filename, string& newlabourcost, int i)
{ // TO UPDATE COST OF BATTERIES FROM FILE
    string labourcost, content;
    fstream read(filename, ios::in);
    while (!(read.eof()))
    {
        getline(read, labourcost);
        if (labourcost.find("Customer " + to_string(i) + " Cost of Labour: ") == 0)
        {
            labourcost = "Customer " + to_string(i) + " Cost of Labour: " + newlabourcost + "Rs";
        }
        content += labourcost + '\n';
    }
    read.close();

    fstream write(filename, ios::out);
    write << content;
    write.close();

    fstream masterwrite("Master_file.txt", ios::app);
    masterwrite << content;
    masterwrite.close();
}

void changetotalcost(string& filename, string& newtotalcost, int i)
{ // TO UPDATE TOTALCOST FROM FILE
    string totalcost, content;
    fstream read(filename, ios::in);
    while (!(read.eof()))
    {
        getline(read, totalcost);
        if (totalcost.find("Customer " + to_string(i) + " Total Cost: ") == 0)
        {
            totalcost = "Customer " + to_string(i) + " Total Cost: " + newtotalcost + "Rs";
        }
        content += totalcost + '\n';
    }
    read.close();

    fstream write(filename, ios::out);
    write << content;
    write.close();
    
    fstream masterwrite("Master_file.txt", ios::app);
    masterwrite << content;
    masterwrite.close();
}
// <FUNCTIONS USED IN UPDATING END HERE>

int roundtonextnumber(float number)
{
    int intpart = int(number);
    if (number>intpart)
    {
        return intpart+1;
    }
    return intpart;
}
int roundToNextTens(int number)
{
    if (number % 10 == 0)
    {
        return number;
    }
    return ((number / 10) + 1) * 10;
}

int main()
{
    cout << "-------------------------------------------------WELCOME TO APNA SOLAR--------------------------------------------------\n\n";
    cout << "Welcome to Apna Solar, where your journey to a sustainable future begins!\nWe're thrilled to have you on board. Here, you'll find innovative solar solutions tailored to your needs,\nensuring you utilize the power of the sun efficiently and affordably.\nLet's embark on this bright adventure together and make your solar dreams a reality!.\n\nEnjoy exploring Apna Solar!\n\n\n";
    cout << setprecision(2);
    char again = 'n';  // INCASE USER WANTS TO REPEAT ALL OF THIS FOLLOWING CODE, again WILL HAVE Y(YES) AS ITS VALUE, IF NOT IT WILL REMAIN n(NO)
    bool exit = false; // IF USER SELECTS EXIT, THE CODE STOPS WITHOUT ASKING THE USER IF HE WANTS TO CONTINUE
    do
    {
        // DISPLAYING MAIN MENU
        cout << "\n\nMAIN MENU\n\n";
        string menu[5] = { "Create New Profile", "Update Profile", "Delete Profile", "View All Profiles", "Exit" };
        int menusize = sizeof(menu) / sizeof(menu[0]);
        displaymenu(menu, menusize);
        int menuchoice;

        do
        {
            cout << "Enter the Corresponding Number of your choice: ";
            cin >> menuchoice;
            while (cin.fail())
            {
                cin.clear();
                cin.ignore(99999, '\n');
                cout << "Invalid Input! Enter the Corresponding Number of your choice: ";
                cin >> menuchoice;
            }
        } while (menuchoice < 1 || menuchoice > menusize);

        // LET'S HAVE A NEW CUSTOMER

        if (menu[menuchoice - 1] == "Create New Profile")
        {
            // PERSONAL INFORMATION
            cout << "\n\nPERSONAL INFORMATION: \n\n";

            i = getivalue();
            cin.ignore();
            cout << "Enter your name: ";
            cin.getline(customer[i].name, 50);
            do
            {
                cout << "Enter your Phone Number (Ensure it is a valid number): ";
                cin >> customer[i].phone;
            } while (!validphonenumber(customer[i].phone));
            do
            {
                cout << "Enter your CNIC (Ensure it is a valid CNIC): ";
                cin >> customer[i].cnic;
            } while (!validcnic(customer[i].cnic));
            do
            {
                cout << "Enter your Age (Minumun Age Required: 15): ";
                cin >> customer[i].age;
                while (cin.fail())
                {
                    cin.clear();
                    cin.ignore(99999, '\n');
                    cout << "Invalid Input Enter again: ";
                    cin >> customer[i].age;
                }
            } while (customer[i].age < 15 || customer[i].age>90);

            // Let's take house information

            cout << "\n\nHOUSE INFORMATION: \n\n";
            cin.ignore();
            cout << "Enter your Home address: ";
            cin.getline(customer[i].address, 100);
            do
            {
                cout << "Enter the size of your house in marlas (where 1 kanal equals 20 marlas): ";
                cin >> customer[i].housesize;
                while (cin.fail())
                {
                    cin.clear();
                    cin.ignore(99999, '\n');
                    cout << "Invalid Input Enter again: ";
                    cin >> customer[i].housesize;
                }
            } while (customer[i].housesize <= 0 || customer[i].housesize>1000);
            cin.ignore();
            do
            {
                cout << "Enter the total number of rooms in your house: ";
                cin >> customer[i].noOfRooms;
                while (cin.fail())
                {
                    cin.clear();
                    cin.ignore(99999, '\n');
                    cout << "Invalid Input Enter again";
                    cin >> customer[i].noOfRooms;
                }
            } while (customer[i].noOfRooms <= 0 || customer[i].noOfRooms>5000);

            // //Appliance Information:

            int fridge, freezer, ac, fans, tv, bulbs;
            cout << "\n\nAPPLIANCES INFORMATION: ";
            for (int j = 1; j <= customer[i].noOfRooms; j++)
            {
                cout << "\n\nNOTE: Enter 0 if an appliance is rarely used for better estimations";
                do
                {
                    cout << "\n\nEnter Number of FRIDGES in room " << j << ": ";
                    cin >> fridge;
                    while (cin.fail())
                    {
                        cin.clear();
                        cin.ignore(99999, '\n');
                        cout << "Invalid Input Enter again";
                        cin >> fridge;
                    }
                } while (fridge < 0 || fridge>10);
                customer[i].noOfApp += fridge;
                customer[i].totalwatts += (fridge * 250 * 20); // ON 20 hours a day
                do
                {
                    cout << "Enter Number of FREEZERS in room " << j << ": ";
                    cin >> freezer;
                    while (cin.fail())
                    {
                        cin.clear();
                        cin.ignore(99999, '\n');
                        cout << "Invalid Input Enter again";
                        cin >> freezer;
                    }
                } while (freezer < 0 || freezer>10);
                customer[i].noOfApp += freezer;
                customer[i].totalwatts += (freezer * 300 * 20); // ON 20 hours a day
                do
                {
                    cout << "Enter Number of BULBS in room " << j << ": ";
                    cin >> bulbs;
                    while (cin.fail())
                    {
                        cin.clear();
                        cin.ignore(99999, '\n');
                        cout << "Invalid Input Enter again";
                        cin >> bulbs;
                    }
                } while (bulbs < 0 || bulbs>20);
                customer[i].noOfApp += bulbs;
                customer[i].totalwatts += (bulbs * 10 * 6); // ON 6 hours a day
                do
                {
                    cout << "Enter Number of AC's in room " << j << ": ";
                    cin >> ac;
                    while (cin.fail())
                    {
                        cin.clear();
                        cin.ignore(99999, '\n');
                        cout << "Invalid Input Enter again";
                        cin >> ac;
                    }
                } while (ac < 0 || ac>10);
                customer[i].noOfApp += ac;
                customer[i].totalwatts += (ac * 1500 * 7); // ON 7 hours a day
                do
                {
                    cout << "Enter Number of FANS in room " << j << ": ";
                    cin >> fans;
                    while (cin.fail())
                    {
                        cin.clear();
                        cin.ignore(99999, '\n');
                        cout << "Invalid Input Enter again";
                        cin >> fans;
                    }
                } while (fans < 0 || fans>20);
                customer[i].noOfApp += fans;
                customer[i].totalwatts += (fans * 50 * 5); // ON 5 hours a day
                do
                {
                    cout << "Enter Number of TV's in room " << j << ": ";
                    cin >> tv;
                    while (cin.fail())
                    {
                        cin.clear();
                        cin.ignore(99999, '\n');
                        cout << "Invalid Input Enter again";
                        cin >> tv;
                    }
                } while (tv < 0 || tv>10);
                customer[i].noOfApp += tv;
                customer[i].totalwatts += (tv * 120 * 5); // ON 5 hours a day
            }
            int acforpeak = ac;
            if (ac > 1)
            {
                do
                {
                    cout << "How many AC's do you want you use simultaneously: ";
                    cin >> acforpeak;
                } while (acforpeak < 0);
            }
            customer[i].peakload += acforpeak * 1500;
            customer[i].totalwatts *= 1.2; // 20% increase to count other small appliances

            // PLATES INFORMATION

            string platescompany[5] = { "Sunpower", "First Solar", "Longi", "Jinko", "Canadian Solar" }; // SOLAR COMPANIES LIST
            string inverterscompany[4] = { "SMA Solar Technology", "Fronius", "Huawei", "Growatt" }; // INVERTER COMPANIES LIST
            string types[3]{ "On-Grid", "Off-Grid", "Hybrid" }; //TYPES OF SYSTEMS
            int sizetypesarr = sizeof(types) / sizeof(types[0]);
            int sizeplatescompanyarr = sizeof(platescompany) / sizeof(platescompany[0]);
            int sizeinvertercomparr = sizeof(inverterscompany) / sizeof(inverterscompany[0]);
            int sizes[3] = { 585, 820, 1000 }, priceperwatt[3] = { 28, 29, 30 }; // SIZES OF PLATES and PRICE PER WATT ACCORDING TO COMPANY
            int sizesizesarr = sizeof(sizes) / sizeof(sizes[0]);
            cout << "\n\nSOLAR PLATES INFORMATION: ";
            delaykaro(3);
            cout << "\n\nNow! we will Enlighten our customer with the Most Trusted and Reliable Companies for Solar Panels.\nAnd He may choose from one of them according to his Comfort and Priority.";
            delaykaro(3);
            platescompanyinfo(platescompany, sizes, priceperwatt, sizeplatescompanyarr, sizesizesarr); // DISPLAYING PANELS OMPANY INFO

            // RECOMMENDATION OF PLATES' platescompany SIZE

            cout << "\nAPNA SOLAR SUGGESTS THAT:";
            if ((customer[i].housesize > 0 && customer[i].housesize <= 5) || (customer[i].totalwatts > 0 && customer[i].totalwatts <= 3000))
                cout << "\n\n==> Based on the size of your house (" << customer[i].housesize << " Marlas) and the energy consumption (" << customer[i].totalwatts << "W) of your house,\nApnaSolar suggests that our Dear Customer Adopts Jinko and Buys the plates of 585W.\nThe final call will be our customer's because that is what we prioritize the most. <==\n\n";
            else if ((customer[i].housesize > 5 && customer[i].housesize <= 10) || (customer[i].totalwatts > 3000 && customer[i].totalwatts <= 6000))
                cout << "\n\n==> Based on the size of your house (" << customer[i].housesize << " Marlas) and the energy consumption (" << customer[i].totalwatts << "W) of your house,\nApnaSolar suggests that our Dear Customer Adopts Canadian Solar and Buys the plates of 820W.\nThe final call will be our customer's because that is what we prioritize the most. <==\n\n";
            else if ((customer[i].housesize > 10) || (customer[i].totalwatts > 6000))
                cout << "\n\n==> Based on the size of your house (" << customer[i].housesize << " Marlas) and the energy consumption (" << customer[i].totalwatts << "W) of your house,\nApnaSolar suggests that our Dear Customer Adopts Sunpower and Buys the plates of 1000W.\nThe final call will be our customer's because that is what we prioritize the most. <==\n\n";

            // ASKING USER HIS FINAL CHOICE
            delaykaro(3);
            int platescompanynumber, sizenumber;
            char plateconfirm;
            do
            {
                cout << "\nLet us know about your choice to proceed further. \n\n";
                cout << "SOLAR COMPANIES\n";
                displaymenu(platescompany, sizeplatescompanyarr);
                do
                {
                    cout << "Choose one of the Companies and Enter the Valid Corresponding Number: ";
                    cin >> platescompanynumber;
                    while (cin.fail())
                    {
                        cin.clear();
                        cin.ignore(99999, '\n');
                        cout << "Invalid Input Enter again: ";
                        cin >> platescompanynumber;
                    }
                } while (platescompanynumber < 1 || platescompanynumber > sizeplatescompanyarr);
                customer[i].platescompany = platescompany[platescompanynumber-1]; // SETTING platescompany

                cout << "\nSIZES\n";
                displaysize(sizes, sizesizesarr);
                do
                {
                    cout << "Choose one of the Sizes and Enter the Valid Corresponding Number: ";
                    cin >> sizenumber;
                    while (cin.fail())
                    {
                        cin.clear();
                        cin.ignore(99999, '\n');
                        cout << "Invalid Input Enter again: ";
                        cin >> sizenumber;
                    }
                } while (sizenumber < 1 || sizenumber > sizesizesarr);
                customer[i].platesize = sizes[sizenumber-1]; // SETS PLATESIZE
           
                cout << "Please Confirm!!\n\n";
                cout << "The platescompany you chose is: " << customer[i].platescompany << " \nand the size of plates you want is: " << customer[i].platesize;
                do
                {
                    cout << "\nIs this Correct? Press Y for Yes and N for No: ";
                    cin >> plateconfirm;
                } while (plateconfirm != 'Y' && plateconfirm != 'N' && plateconfirm != 'y' && plateconfirm != 'n');
                if (plateconfirm == 'y' || plateconfirm == 'Y')
                {
                    cout << "\nProcessing.......";
                    delaykaro(3);
                    cout << "\nYour Respected Choice has been Finalized.\n";
                }

            } while (plateconfirm == 'n' || plateconfirm == 'N');

            

            // NUMBER OF PLATES CALCULATION
            customer[i].kitniplates = numberofplates(customer[i].totalwatts, customer[i].platesize);

            // COST OF PLATES CALCULATION
            customer[i].costofplates = costofplates(customer[i].kitniplates, customer[i].platesize, customer[i].platescompany);
            customer[i].totalcost += customer[i].costofplates; // Added panels cost to total cost
            

            //ASKING ABOUT INVERTERS AND TYPE OF SOLAR SYSTEM
            delaykaro(3);
            cout << "\n\nNow! we will Enlighten our customer with the Most Trusted and Reliable Companies for Inverters.\nAnd He may choose from one of them according to his Taste.";
            delaykaro(3);
            invertercompanyinfo(inverterscompany, sizeinvertercomparr); // DISPLAYING INVERTER COMPANY INFO
            char confirminverter;
            do
            {
                int inverternum;

                cout << "\nLet us know about your choice to proceed further. \n\n";
                cout << "INVERTER COMPANIES\n";
                displaymenu(inverterscompany, sizeinvertercomparr);
                do
                {
                    cout << "Choose one of the Companies and Enter the Valid Corresponding Number: ";
                    cin >> inverternum;
                } while (inverternum < 1 || inverternum > 4);
                customer[i].invertercompany = inverterscompany[inverternum-1];

                cout << "Please Enlighten Us With the Type Of System you want at your House: \n";
                int typenum;
                cout << "\nTYPES OF SYSTEMS: \n";
                displaymenu(types, sizetypesarr);
                do
                {
                    cout << "Choose one of the Types and Enter the Valid Corresponding Number: ";
                    cin >> typenum;
                    while (cin.fail())
                    {
                        cin.clear();
                        cin.ignore(99999, '\n');
                        cout << "Invalid Input Enter again: ";
                        cin >> typenum;
                    }
                } while (typenum < 1 || typenum > 3);
                customer[i].systemtype = types[typenum - 1];

                cout << "The Company of Inverter you chose is: " << customer[i].invertercompany // CONFIRMATION
                    << " \nand the Type of System is : " << customer[i].systemtype;
                do
                {
                    cout << "\nIs this Correct? Press Y for Yes and N for No: ";
                    cin >> confirminverter;
                } while (confirminverter != 'Y' && confirminverter != 'N' && confirminverter != 'y' && confirminverter != 'n');
                if (confirminverter == 'y' || confirminverter == 'Y')
                {
                    cout << "\nProcessing.......";
                    delaykaro(3);
                    cout << "\nYour Respected Choice has been Finalized.\n";
                }
            } while (confirminverter == 'n' || confirminverter == 'N');

            if (customer[i].systemtype == "On-Grid")
            {
                float daytimewatts;
                do {
                    cout << "\nGive an estimate percentage of how much Energy do you use during the Daytime (Enter Valid value 1-99%): ";
                    cin >> daytimewatts;
                    while (cin.fail())
                    {
                        cin.clear();
                        cin.ignore(99999, '\n');
                        cout << "Invalid Input Enter again: ";
                        cin >> daytimewatts;
                    }
                } while (daytimewatts < 1 || daytimewatts>99);
                customer[i].inverterrating = roundToNextTens(((daytimewatts / 100) * customer[i].totalwatts) / 6000);

                if (customer[i].inverterrating <= 10)
                    customer[i].costofinverter = 150000;
                else if (customer[i].inverterrating <= 20)
                    customer[i].costofinverter = 220000;
                else if (customer[i].inverterrating <= 30)
                    customer[i].costofinverter = 250000;
                else if (customer[i].inverterrating <= 50)
                    customer[i].costofinverter = 40000;
                else if (customer[i].inverterrating <= 100)
                    customer[i].costofinverter = 750000;
                else
                    customer[i].costofinverter = 1000000;

            }
            else if (customer[i].systemtype == "Off-Grid")
            {
                customer[i].inverterrating = (customer[i].peakload - 300) / 1000 + 1;
                if (customer[i].totalwatts / 6000 > customer[i].inverterrating) // 6 hours of sun
                    customer[i].inverterrating = customer[i].totalwatts / 6000;
                if (customer[i].inverterrating > 10)
                    customer[i].inverterrating = roundToNextTens(customer[i].inverterrating);
                if (customer[i].inverterrating <= 3)
                    customer[i].costofinverter = 20000;
                else if (customer[i].inverterrating == 4)
                    customer[i].costofinverter = 30000;
                else if (customer[i].inverterrating == 5)
                    customer[i].costofinverter = 40000;
                else if (customer[i].inverterrating <= 8)
                    customer[i].costofinverter = 60000;
                else if (customer[i].inverterrating <= 10)
                    customer[i].costofinverter = 75000;
                else if (customer[i].inverterrating <= 30)
                    customer[i].costofinverter = 180000;
                else
                    customer[i].costofinverter = 300000;

                
            }

            else {
                customer[i].inverterrating = (customer[i].peakload - 300) / 1000 + 1;
                if (customer[i].totalwatts / 6000 > customer[i].inverterrating) // 6 hours of sun
                    customer[i].inverterrating = customer[i].totalwatts / 6000;
                if (customer[i].inverterrating > 10)
                    customer[i].inverterrating = roundToNextTens(customer[i].inverterrating);

                if (customer[i].inverterrating <= 3)
                    customer[i].costofinverter = 40000;
                else if (customer[i].inverterrating == 4)
                    customer[i].costofinverter = 60000;
                else if (customer[i].inverterrating == 5)
                    customer[i].costofinverter = 75000;
                else if (customer[i].inverterrating <= 8)
                    customer[i].costofinverter = 100000;
                else if (customer[i].inverterrating <= 10)
                    customer[i].costofinverter = 120000;
                else if (customer[i].inverterrating <= 30)
                    customer[i].costofinverter = 200000;
                else
                    customer[i].costofinverter = 300000;
            }
            cout << "\nAPNA SOLAR SUGGESTS THAT:";
            cout << "\n\n==>According to your selection of " << customer[i].systemtype << " and your usage, you will need a " << customer[i].inverterrating << "kW inverter of " << customer[i].invertercompany << ".<==\n";
            customer[i].totalcost += customer[i].costofinverter;

            //ESTIMATING COST OF BATTERIES
            if(customer[i].systemtype=="Off-Grid" || customer[i].systemtype == "Hybrid")
            {
                delaykaro(3);
                cout << "\n\nNow! we will Enlighten our customer with the types of Batteries.\nThere are two types of Batteries: \n1)Dry Batteries.\n2)Water Resistant Batteries.\n\n";
                string battery[3] = { "Lead Acid","Lithium Ion","Lithium Ion Iron Phosphate Life P04" }; // BATTERIES ARRAY
                int sizebatteryarr = sizeof(battery) / sizeof(battery[0]);
                delaykaro(3);
                cout << "BATTERIES:\n";
                batteryinfo(battery, sizebatteryarr);
                cout << "\nLet us know about your choice to proceed further. \n\n";
                cout << "BATTERY\n";
                int batterychoice;
                char batteryconfirm;
                do
                {
                    do
                    {
                        displaymenu(battery, sizebatteryarr);
                        cout << "Choose one of the Types of Batteries and Enter the Valid Corresponding Number: ";
                        cin >> batterychoice;
                        while (cin.fail())
                        {
                            cin.clear();
                            cin.ignore(99999, '\n');
                            cout << "Invalid Input Enter again: ";
                            cin >> batterychoice;
                        }
                    } while (batterychoice < 1 || batterychoice > sizebatteryarr);
                    customer[i].batterytype = battery[batterychoice - 1];
                    do
                    {
                        cout << "Enter Size of Battery (100/200): ";
                        cin >> customer[i].batterysize;
                        while (cin.fail())
                        {
                            cin.clear();
                            cin.ignore(99999, '\n');
                            cout << "Invalid Input Enter again: ";
                            cin >> customer[i].batterysize;
                        }
                    } while (customer[i].batterysize != 100 && customer[i].batterysize != 200);
                    cout << "The Type of Battery you chose is: " << customer[i].batterytype // CONFIRMATION
                        << " \nThe Size of Battery is : " << customer[i].batterysize;
                    do
                    {
                        cout << "\nIs this Correct? Press Y for Yes and N for No: ";
                        cin >> batteryconfirm;
                    } while (batteryconfirm != 'Y' && batteryconfirm != 'N' && batteryconfirm != 'y' && batteryconfirm != 'n');
                    if (batteryconfirm == 'y' || batteryconfirm == 'Y')
                    {
                        cout << "\nProcessing.......";
                        delaykaro(3);
                        cout << "\nYour Respected Choice has been Finalized.\n";
                    }
                } while (batteryconfirm == 'n' || batteryconfirm == 'N');

                if (customer[i].batterytype == "Lead Acid") {
                    if (customer[i].batterysize == 100)
                        customer[i].numberofbatteries = roundtonextnumber(customer[i].totalwatts / float(12000)); //12 Units
                    else
                        customer[i].numberofbatteries = roundtonextnumber(customer[i].totalwatts / float(24000)); //24 Units
                }
                else if (customer[i].batterytype == "Lithium Ion") {
                    if (customer[i].batterysize == 100)
                        customer[i].numberofbatteries = roundtonextnumber(customer[i].totalwatts / float(24000)); //24 Units
                    else
                        customer[i].numberofbatteries = roundtonextnumber(customer[i].totalwatts / float(48000)); //48 Units
                }
                else {
                    if (customer[i].batterysize == 100)
                        customer[i].numberofbatteries = roundtonextnumber(customer[i].totalwatts / float(24000)); //24 Units
                    else
                        customer[i].numberofbatteries = roundtonextnumber(customer[i].totalwatts / float(48000)); //48 Units
                }
                cout << "\nAPNA SOLAR SUGGESTS THAT:";
                cout << "\n\n==> According to your selection of " << customer[i].batterytype << " and size of " << customer[i].batterysize << " Ampere, you will need " << customer[i].numberofbatteries << " Batteries, But still we prioritize Your choice. <== \n";

                do
                {
                    cout << "Enter Number of Batteries: ";
                    cin >> customer[i].numberofbatteries;
                    while (cin.fail())
                    {
                        cin.clear();
                        cin.ignore(99999, '\n');
                        cout << "Invalid Input Enter again: ";
                        cin >> customer[i].numberofbatteries;
                    }
                } while (customer[i].numberofbatteries < 0 || customer[i].numberofbatteries >5);

                if (customer[i].batterytype == "Lead Acid") {
                    if (customer[i].batterysize == 100)
                        customer[i].costofbattery = customer[i].numberofbatteries * 20000;
                    else
                        customer[i].costofbattery = customer[i].numberofbatteries * 30000;
                }
                else if (customer[i].batterytype == "Lithium Ion") {
                    if (customer[i].batterysize == 100)
                        customer[i].costofbattery = customer[i].numberofbatteries * 300000;
                    else
                        customer[i].costofbattery = customer[i].numberofbatteries * 500000;
                }
                else {
                    if (customer[i].batterysize == 100)
                        customer[i].costofbattery = customer[i].numberofbatteries * 150000;
                    else
                        customer[i].costofbattery = customer[i].numberofbatteries * 250000;
                }

                customer[i].totalcost += customer[i].costofbattery; // ADDING TO TOTAL
            }

            //FRAMES

            cout << "\n\nFRAMES: \n\n";
            delaykaro(3);
            cout << "With Solar Panels, Their Frames are also required for Longer Exposure To Sunlight.\nYou require a total of " << customer[i].kitniplates << ", so will be the number of frames";
            customer[i].costofframes = (customer[i].kitniplates * 5000);
            customer[i].totalcost += customer[i].costofframes;

            //COST OF LABOUR
            delaykaro(3);
            cout << "\n\nLABOUR COST: The Labour Cost will be 6 Rupees per Watt\n";
            customer[i].labourcost = costoflabour(customer[i].platesize, customer[i].kitniplates);
            customer[i].totalcost += customer[i].labourcost;
            //PROVIDING SUMMARY
            cout << "\nLet us Cook Now...................... ";
            delaykaro(5);
            cout << "\n\nSUMMARY:\n\n";
            cout << "Solar Panels Company: " << customer[i].platescompany << endl;
            cout << "Number of Plates Required: " << customer[i].kitniplates << endl;
            cout << "Cost of Plates: " << customer[i].costofplates << " Rs\n";
            cout << "Inverter Company" << customer[i].invertercompany << endl;
            cout << "Cost of Inverter: " << customer[i].costofinverter << " Rs\n";
            cout << "Battery Type: " << customer[i].batterytype << endl;
            cout << "Cost of Batteries: " << customer[i].costofbattery << " Rs\n";
            cout << "Cost of Frames: " << customer[i].costofframes << " Rs\n";
            cout << "Cost of Labour: " << customer[i].labourcost << " Rs\n";
            cout << "Total Final Cost: " << customer[i].totalcost << " Rs\n";
            // FILE HANDLING
            //WRITES INDIVIDUAL RECORDS
            fstream info(customer[i].cnic + ".txt", ios::out);
            info << "__________________________________________________________________________________________________________________________________";
            info << "\n\nCUSTOMER " << i << " INFORMATION\n\n";
            info << "Customer " << i << " Name: " << customer[i].name << endl;
            info << "Customer " << i << " CNIC: " << customer[i].cnic << endl;
            info << "Customer " << i << " Phone Number: " << customer[i].phone << endl;
            info << "Customer " << i << " Age: " << customer[i].age << endl;
            info << "Customer " << i << " House Address: " << customer[i].address << endl;
            info << "Customer " << i << " House size: " << customer[i].housesize << endl;
            info << "Customer " << i << " Number of Rooms: " << customer[i].noOfRooms << endl;
            info << "Customer " << i << " Number of Appliances: " << customer[i].noOfApp << endl;
            info << "Customer " << i << " Total Energy Consumption: " << customer[i].totalwatts << " W" << endl;

            info << "\nSOLAR PANELS INFORMATION\n\n";
            info << "Customer " << i << " Panels Company: " << customer[i].platescompany << endl;
            info << "Customer " << i << " Selected Size of Plates: " << customer[i].platesize << " W" << endl;
            info << "Customer " << i << " Number of Plates: " << customer[i].kitniplates << endl;
            info << "Customer " << i << " Cost of Plates: " << customer[i].costofplates << " Rs" << endl;

            info << "\nSYSTEM AND INVERTER INFORMATION\n\n";
            info << "Customer " << i << " System Type: " << customer[i].systemtype << endl;
            info << "Customer " << i << " Inverter Company: " << customer[i].invertercompany << endl;
            info << "Customer " << i << " Inverter Rating: " << customer[i].inverterrating << " kW" << endl;
            info << "Customer " << i << " Cost of Inverter: " << customer[i].costofinverter << " Rs" << endl;

            info << "\nBATTERY\n\n";
            info << "Customer " << i << " Battery Type: " << customer[i].batterytype << endl;
            info << "Customer " << i << " Size of Battery: " << customer[i].batterysize << " Ampere" << endl;
            info << "Customer " << i << " Number of Batteries: " << customer[i].numberofbatteries << endl;
            info << "Customer " << i << " Cost of Batteries: " << customer[i].costofbattery << " Rs" << endl;

            info << "\nFRAMES\n\n";
            info << "Customer " << i << " Number of Frames: " << customer[i].kitniplates << endl;
            info << "Customer " << i << " Cost of Frames: " << customer[i].costofframes << " Rs" << endl;

            info << "\nLABOUR\n\n";
            info << "Customer " << i << " Cost of Labour: " << customer[i].labourcost << " Rs" << endl;

            info << "\nTOTAL COST\n";
            info << "Customer " << i << " Total Cost: " << customer[i].totalcost << " Rs" << endl;

            info.close();

            // BACKUP MASTER FILE, CONTAINS EVERY TRANSACTION, EVERY UPDATE
            fstream masterinfo("Master_file.txt", ios::out | ios::app);
            masterinfo << "__________________________________________________________________________________________________________________________________";
            masterinfo << "\n\nCUSTOMER " << i << " INFORMATION\n\n";
            masterinfo << "Customer " << i << " Name: " << customer[i].name << endl;
            masterinfo << "Customer " << i << " CNIC: " << customer[i].cnic << endl;
            masterinfo << "Customer " << i << " Phone Number: " << customer[i].phone << endl;
            masterinfo << "Customer " << i << " Age: " << customer[i].age << endl;
            masterinfo << "Customer " << i << " House Address: " << customer[i].address << endl;
            masterinfo << "Customer " << i << " House size: " << customer[i].housesize << endl;
            masterinfo << "Customer " << i << " Number of Rooms: " << customer[i].noOfRooms << endl;
            masterinfo << "Customer " << i << " Number of Appliances: " << customer[i].noOfApp << endl;
            masterinfo << "Customer " << i << " Total Energy Consumption: " << customer[i].totalwatts << " W" << endl;

            masterinfo << "\nSOLAR PANELS INFORMATION\n\n";
            masterinfo << "Customer " << i << " Panels Company: " << customer[i].platescompany << endl;
            masterinfo << "Customer " << i << " Selected Size of Plates: " << customer[i].platesize << " W" << endl;
            masterinfo << "Customer " << i << " Number of Plates: " << customer[i].kitniplates << endl;
            masterinfo << "Customer " << i << " Cost of Plates: " << customer[i].costofplates << " Rs" << endl;

            masterinfo << "\nSYSTEM AND INVERTER INFORMATION\n\n";
            masterinfo << "Customer " << i << " System Type: " << customer[i].systemtype << endl;
            masterinfo << "Customer " << i << " Inverter Company: " << customer[i].invertercompany << endl;
            masterinfo << "Customer " << i << " Inverter Rating: " << customer[i].inverterrating << " kW" << endl;
            masterinfo << "Customer " << i << " Cost of Inverter: " << customer[i].costofinverter << " Rs" << endl;

            masterinfo << "\nBATTERY\n\n";
            masterinfo << "Customer " << i << " Battery Type: " << customer[i].batterytype << endl;
            masterinfo << "Customer " << i << " Size of Battery: " << customer[i].batterysize << " Ampere" << endl;
            masterinfo << "Customer " << i << " Number of Batteries: " << customer[i].numberofbatteries << endl;
            masterinfo << "Customer " << i << " Cost of Batteries: " << customer[i].costofbattery << " Rs" << endl;

            masterinfo << "\nFRAMES\n\n";
            masterinfo << "Customer " << i << " Number of Frames: " << customer[i].kitniplates << endl;
            masterinfo << "Customer " << i << " Cost of Frames: " << customer[i].costofframes << " Rs" << endl;

            masterinfo << "\nTOTAL COST\n";
            masterinfo << "Customer " << i << " Total Cost: " << customer[i].totalcost << " Rs" << endl;

            masterinfo.close();

            //CSV FILE FOR RECORDS OF CUSTOMERS
            fstream excel("Records.csv", ios::app);
            if (i == 1) excel << "Customer #,Name,Age,Phone#,House Address,System Type,Panels Company,Cost of Panels,Cost of Inverter,Cost of Batteries,Cost of Frames,Total Cost\n";
            excel << i << ","<< customer[i].name << ","<< customer[i].age << "," << customer[i].phone << ","<< customer[i].address << ","<< customer[i].systemtype << ","<< customer[i].platescompany << ","<< customer[i].costofplates << ","<< customer[i].costofinverter << ","<< customer[i].costofbattery << ","<< customer[i].costofframes << ","<< customer[i].totalcost << "\n";
        }
        
        // LET'S UPDATE

        else if (menu[menuchoice - 1] == "Update Profile")
        {
            do
            {
                cout << "\n\nEnter your CNIC (Ensure it is a valid CNIC): ";
                cin >> customer[i].cnic;
            } while (!validcnic(customer[i].cnic));

            string filename = customer[i].cnic + ".txt"; // CUSTOMER FILE NAME BASED ON CNIC
            // i IS THE CUSTOMER NUMBER
            if (fileexists(filename))
            {
                int customeri = stoi(geticustomer(filename));
                string name = getname(filename, customeri);
                cout << "\nWelcome " << name << "!!" << endl;
                cout << "\n\nWhat do you want to update in your profile?" << endl;
                // MENU TO UPDATE INFO
                string menutoupdate[6] = { "Name", "Phone Number", "House Address", "Age", "Number of Appliances","Number of Batteries"};
                int updatemenusize = sizeof(menutoupdate) / sizeof(menutoupdate[0]);
                displaymenu(menutoupdate, updatemenusize);
                int choice;
                do
                {
                    cout << "Enter the Corresponding Number of your choice: ";
                    cin >> choice;
                    while (cin.fail())
                    {
                        cin.clear();
                        cin.ignore(99999, '\n');
                        cout << "Invalid Input Enter again: ";
                        cin >> choice;
                    }
                } while (choice < 1 || choice > updatemenusize);
                if (menutoupdate[choice - 1] == "Name") // UPDATING NAME
                {
                    cout << "Current name: " << name << endl;
                    cout << "New Name: ";
                    cin.ignore();
                    cin.getline(customer[i].name, 50);
                    string newname = customer[i].name;
                    changename(filename, newname, customeri);
                }
                else if (menutoupdate[choice - 1] == "Phone Number") // UPDATING PHONE NUMBER
                {
                    string phone = getphone(filename, customeri);
                    cout << "Current Phone Number: " << phone << endl;
                    cin.ignore();
                    do
                    {
                        cout << "New Phone Number (Ensure Validation): ";
                        cin >> customer[i].phone;
                    } while (!validphonenumber(customer[i].phone));
                    string newphone = customer[i].phone;
                    changephone(filename, newphone, customeri);
                }
                else if (menutoupdate[choice - 1] == "House Address") // UPDATING HOUSE ADDRESS
                {
                    string address = getaddress(filename, customeri);
                    cout << "Current Home Address: " << address << endl;
                    cout << "New Home Address: ";
                    cin.ignore();
                    cin.getline(customer[i].address, 50);
                    string newaddress = customer[i].address;
                    changeaddress(filename, newaddress, customeri);
                }
                else if (menutoupdate[choice - 1] == "Age") // UPDATING Birthdate
                {
                    string Birthdate = getage(filename, customeri);
                    cout << "Current Age: " << Birthdate << endl;
                    cin.ignore();
                    do
                    {
                        cout << "New Age (Minimum Age Required: 15): ";
                        cin >> customer[i].age;
                        while (cin.fail())
                        {
                            cin.clear();
                            cin.ignore(99999, '\n');
                            cout << "Invalid Input Enter again: ";
                            cin >> customer[i].age;
                        }
                    } while (customer[i].age < 15 || customer[i].age>90);
                    string newAge = to_string(customer[i].age);
                    changeage(filename, newAge, customeri);
                }
                else if (menutoupdate[choice - 1] == "Number of Appliances") // UPDATING NUMBER OF APPLIANCES
                {
                    int fridge, freezer, ac, fans, tv, bulbs;
                    customer[i].noOfApp = stoi(getnoOfApp(filename, customeri));
                    customer[i].totalwatts = stoi(gettotalwatts(filename, customeri));
                    do
                    {
                        cout << "\n\nEnter Number of FRIDGES to Include: ";
                        cin >> fridge;
                        while (cin.fail())
                        {
                            cin.clear();
                            cin.ignore(99999, '\n');
                            cout << "Invalid Input Enter again: ";
                            cin >> fridge;
                        }
                    } while (fridge < 0 || fridge >10);
                    customer[i].noOfApp += fridge;
                    customer[i].totalwatts += (fridge * 250 * 20); // ON 20 hours a day
                    do
                    {
                        cout << "Enter Number of FREEZERS to Include: ";
                        cin >> freezer;
                        while (cin.fail())
                        {
                            cin.clear();
                            cin.ignore(99999, '\n');
                            cout << "Invalid Input Enter again: ";
                            cin >> freezer;
                        }
                    } while (freezer < 0 || freezer>10);
                    customer[i].noOfApp += freezer;
                    customer[i].totalwatts += (freezer * 300 * 20); // ON 20 hours a day
                    do
                    {
                        cout << "Enter Number of BULBS to Include: ";
                        cin >> bulbs;
                        while (cin.fail())
                        {
                            cin.clear();
                            cin.ignore(99999, '\n');
                            cout << "Invalid Input Enter again: ";
                            cin >> bulbs;
                        }
                    } while (bulbs < 0 || bulbs>20);
                    customer[i].noOfApp += bulbs;
                    customer[i].totalwatts += (bulbs * 10 * 6); // ON 6 hours a day
                    do
                    {
                        cout << "Enter Number of AC's to Include: ";
                        cin >> ac;
                        while (cin.fail())
                        {
                            cin.clear();
                            cin.ignore(99999, '\n');
                            cout << "Invalid Input Enter again: ";
                            cin >> ac;
                        }
                    } while (ac < 0 || ac>10);
                    customer[i].noOfApp += ac;
                    customer[i].totalwatts += (ac * 1500 * 7); // ON 7 hours a day
                    do
                    {
                        cout << "Enter Number of FANS to Include: ";
                        cin >> fans;
                        while (cin.fail())
                        {
                            cin.clear();
                            cin.ignore(99999, '\n');
                            cout << "Invalid Input Enter again: ";
                            cin >> fans;
                        }
                    } while (fans < 0 || fans >15);
                    customer[i].noOfApp += fans;
                    customer[i].totalwatts += (fans * 50 * 5); // ON 5 hours a day
                    do
                    {
                        cout << "Enter Number of TV's to Include: ";
                        cin >> tv;
                        while (cin.fail())
                        {
                            cin.clear();
                            cin.ignore(99999, '\n');
                            cout << "Invalid Input Enter again: ";
                            cin >> tv;
                        }
                    } while (tv < 0 || tv>5);
                    customer[i].noOfApp += tv;
                    customer[i].totalwatts += (tv * 120 * 5); // ON 5 hours a day

                    customer[i].totalwatts *= 1.05; // 5% increase to count other small appliances

                    string newnoofapp = to_string(customer[i].noOfApp);       // int converted to string to write
                    string newtotalwatts = to_string(customer[i].totalwatts); // int converted to string to write

                    changenoofapp(filename, newnoofapp, customeri);       // changed total number of appliances
                    changetotalwatts(filename, newtotalwatts, customeri); // changed total energy consumption

                    customer[i].platesize = stoi(getplatesize(filename, customeri));                         // converted string of platesize from file to integer
                    customer[i].kitniplates = numberofplates(customer[i].totalwatts, customer[i].platesize); // Again Calculating Plate size

                    string newkitniplates = to_string(customer[i].kitniplates); // converting to string to overwrite new number of plates in file

                    changekitniplates(filename, newkitniplates, customeri); // changed number of plates in file
                    changeframes(filename, newkitniplates, customeri);//changed number of frames
                    customer[i].labourcost = stoi(getlabourcost(filename, customeri));

                    string platescompany = getplatescompany(filename, customeri);
                    string puranacostofplates = getcostofplates(filename, customeri);
                    string puranacostofframes = getcostofframes(filename, customeri);
                    string puranacostoflabour = to_string(customer[i].labourcost);

                    customer[i].costofplates = costofplates(customer[i].kitniplates, customer[i].platesize, platescompany); // Calculating new cost of new plates
                    customer[i].costofframes = (customer[i].kitniplates * 5000);
                    customer[i].labourcost = costoflabour(customer[i].platesize, customer[i].kitniplates);
                    string newcostofplates = to_string(customer[i].costofplates); // Converting to string to overwrite new cost of plates in file
                    string newcostofframes = to_string(customer[i].costofframes);
                    string newcostoflabour = to_string(customer[i].labourcost);
                    changecostofplates(filename, newcostofplates, customeri); // Changed cost of plates in file
                    changeframescost(filename, newcostofframes, customeri);
                    changelabourcost(filename, newcostoflabour, customeri);
                    int platesdifference = stoi(newcostofplates) - stoi(puranacostofplates);  // Difference between cost of new plates and plates already there
                    int framesdifference = stoi(newcostofframes) - stoi(puranacostofframes);
                    int labourdifference = stoi(newcostoflabour) - stoi(puranacostoflabour);
                    customer[i].totalcost = stoi(gettotalcost(filename, customeri)) + platesdifference+framesdifference+labourdifference; // adding only difference of new and old plates to totalcost as this makes sense bhai

                    string newtotalcost = to_string(customer[i].totalcost); // converting new cost to string to overwrite in file

                    changetotalcost(filename, newtotalcost, customeri); // changing total cost in file. YAY!!
                }
                else if (menutoupdate[choice - 1] == "Number of Batteries") {  // UPDATING NUMBER OF BATTERIES
                    customer[i].systemtype = getsystemtype(filename, customeri);
                    if (customer[i].systemtype == "Off-Grid" || customer[i].systemtype == "Hybrid")
                    {
                        string numberofbattery = getnumberofbatteries(filename, customeri);
                        cout << "Current Number of Batteries: " << numberofbattery << endl;
                        cin.ignore();
                        do
                        {
                            cout << "Enter new Number of Battteries(0-4): ";
                            cin >> customer[i].numberofbatteries;
                            while (cin.fail())
                            {
                                cin.clear();
                                cin.ignore(99999, '\n');
                                cout << "Invalid Input Enter again: ";
                                cin >> customer[i].numberofbatteries;
                            }
                        } while (customer[i].numberofbatteries < 0 || customer[i].numberofbatteries>4);
                        string newbatterynumber = to_string(customer[i].numberofbatteries);
                        string batterysize = getbatterysize(filename, customeri);
                        int puranabatterysize = stoi(batterysize);
                        string batterytype = getbatterytype(filename, customeri);
                        string puranabatterycost = getbatterycost(filename, customeri);
                        if (batterytype == "Lead Acid") {
                            if (puranabatterysize == 100) customer[i].costofbattery = (15000 * customer[i].numberofbatteries);
                            else customer[i].costofbattery = (25000 * customer[i].numberofbatteries);
                        }
                        else if (batterytype == "Lithium Ion") {
                            if (puranabatterysize == 100) customer[i].costofbattery = (300000 * customer[i].numberofbatteries);
                            else customer[i].costofbattery = (500000 * customer[i].numberofbatteries);
                        }
                        else {
                            if (puranabatterysize == 100) customer[i].costofbattery = (150000 * customer[i].numberofbatteries);
                            else customer[i].costofbattery = (250000 * customer[i].numberofbatteries);
                        }
                        string newcostofbattery = to_string(customer[i].costofbattery);
                        int batterydifference = stoi(newcostofbattery) - stoi(puranabatterycost);
                        customer[i].totalcost = stoi(gettotalcost(filename, customeri)) + batterydifference;
                        string newtotalcost = to_string(customer[i].totalcost);
                        changebatterynumber(filename, newbatterynumber, customeri);//changing number of batteries
                        changebatterycost(filename, newcostofbattery, customeri); // changing cost of batteries
                        changetotalcost(filename, newtotalcost, customeri);
                    }
                    else
                        cout << "\nBatteries cannot be included in " << customer[i].systemtype << " System." << endl;
                }
                cout << "Updating your Information.............";
                delaykaro(5);
                cout << "\n\nInformation has been Successfully Updated";
            }
            else
            {
                cout << "File does not exist, Create A new File First..\n\n";
            }
        }
        // DELETION OF AN ALREADY EXISTING FILE

        else if (menu[menuchoice - 1] == "Delete Profile")
        {
            cout << "\nDELETE";
            do
            {
                cout << "\n\nEnter your CNIC (Ensure it is a valid CNIC): ";
                cin >> customer[i].cnic;
            } while (!validcnic(customer[i].cnic));
            string filename = customer[i].cnic + ".txt";

            if (fileexists(filename))
            {
                int customeri = stoi(geticustomer(filename));
                string name = getname(filename, customeri);
                char confirmtodelete;
                do
                {
                    cout << "\nDear " << name << ", Are you sure you want to delete this profile? Press Y for Yes and N for No: ";
                    cin >> confirmtodelete;
                } while (confirmtodelete != 'Y' && confirmtodelete != 'N' && confirmtodelete != 'y' && confirmtodelete != 'n');
                if (confirmtodelete == 'y' || confirmtodelete == 'Y')
                {
                    int state = remove(filename.c_str());
                    if (!state)
                    {
                        cout << "\nDeleting...............";
                        delaykaro(5);
                        cout << "\n\nFile Deleted Successfully..\n";
                    }
                    else
                        cout << "\nThere was an error Deleting the file..\n";
                }
                else
                {
                    delaykaro(2);
                    cout << "That's My Boy!!\n";
                }
            }
            else if (!(fileexists(filename)))
            {
                cout << "\nMere pyare bhai, File does not exist so how can you delete it? Make a Profile First, then Delete it if you want. Thankyou..\n";
            }
        }
        
        //VIEW ALL PROFILES PART
        else if (menu[menuchoice - 1] == "View All Profiles")
        {
            string apnasolardir = "C:\\Documents\\lab codes c++\\PF assignment 1st Semester Project";
            viewallfiles(apnasolardir);
        }

        // EXIT WALA PART, WAISE KOI ZAROORAT NHI END PAR POOCHNA HA APNE SE BHI, LEKIN CHALO KOI BAAT NHI, THIS WAY CUSTOMER CAN EXIT IN TWO WAYS, THE WAY HE LIKES
        else if (menu[menuchoice - 1] == "Exit")
        {
            exit = true;
            cout << "Exiting the Program....................";
            delaykaro(2);
            cout << "\n\nHave a Nice Day Sir!\n\n";
        }

        if (!exit)
        {
            do
            {
                cout << "\n\nDo you Want to Keep Surfing?? "
                    << "\nPress Y to Explore or N to Exit: ";
                cin >> again;
            } while (again != 'Y' && again != 'N' && again != 'y' && again != 'n');
            if (again == 'n' || again == 'N')
            {
                cout << "\nExiting the Program.................";
                delaykaro(2);
                cout << "\n\nHave a Nice Day Sir!\n\n";
            }
        }
    }
    while ((again == 'y' || again == 'Y') && !exit);
}
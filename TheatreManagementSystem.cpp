// Password = "Mohib Ali"
#include <iostream>
#include <cstring>
#include <Windows.h>
#include <conio.h>
#include <fstream>
using namespace std;
class DataAccess
{
protected:
    string **data;
    int rows;
    int col;
    int rowData;

public:
    DataAccess(int c = 10, int cl = 3)
    {
        rowData = c, rows = 0, col = cl;
        data = new string *[rowData];
        for (int i = 0; i < rowData; i++)
        {
            data[i] = new string[col];
        }
    }
    string **getData(const char *dataFile);
    int getRows() { return rows; }
    int getColumns() { return col; }
    int getRowData() { return rowData; }
    void setData(string **arr, int row, int rD)
    {
        data = arr;
        rows = row;
        rowData = rD;
    }
    void exportData(const char *datafile);
};
string **DataAccess::getData(const char *dataFile)
{
    rows = 0;
    ifstream file;
    file.open(dataFile, ios::app);
    while (!file.eof())
    {
        string temp_row = "";
        getline(file, temp_row);
        if (temp_row == "")
        {
            rows++;
            continue;
        }
        int column = 0;
        string temp_col = "";
        for (int i = 0; i < temp_row.length(); i++)
        {
            if (temp_row[i] != ',')
            {
                temp_col += temp_row[i];
            }
            else
            {
                data[rows][column] = temp_col;
                temp_col = "";
                column++;
            }
        }
        rows++;

        if (rows == rowData)
        {
            rows--;

            rowData *= 2;

            string **new2Darray = new string *[rowData];
            for (int i = 0; i < rowData; i++)
            {
                new2Darray[i] = new string[col];
            }

            for (int i = 0; i < rows; i++)
            {
                for (int j = 0; j < col; j++)
                {
                    new2Darray[i][j] = data[i][j];
                }
            }

            for (int i = 0; i < rows; i++)
            {
                delete[] data[i];
            }
            delete[] data;

            data = new2Darray;

            rows++;
        }
    }
    file.close(); // closing file
    return data;
}
void DataAccess::exportData(const char *datafile)
{
    ofstream backend;
    backend.open(datafile);
    for (int i = 0; i < rows; i++)
    {
        for (int j = 0; j < col; j++)
        {
            backend << data[i][j] << ',';
        }
        if (i < rows - 1)
        {
            backend << endl;
        }
    }
}
// $$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$     FOR DATA ACCESS     &&&&&&&&&&&&&&&&&&&&&&&&&&&&&&&&&&&&&&&&&&&&&&&&
void input()
{
    cout << "\t\t\t****************************************\t\t\t\n";
    cout << "\t\t\t%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%\t\t\t\n";
    cout << "\t\t\t\t\t1. CARTOON SHOW \n";
    cout << "\t\t\t\t\t2. HOLLYWOOD SHOWS \n";
    cout << "\t\t\t\t\t3. BOLLYWOOD SHOWS \n";
    cout << "\t\t\t\t\t0. RETURN \n";
    cout << "\t\t\t****************************************\t\t\t\n";
    cout << "\t\t\t%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%\t\t\t\n";
}
// $$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$     FOR INPUT    &&&&&&&&&&&&&&&&&&&&&&&&&&&&&&&&&&&&&&&&&&&&&&&&

class Shows
{
public:
    int totalShowPerType;
    virtual void displayShows() = 0;
    virtual void addShow(string n, string t, string p) = 0;
    virtual void removeShow(const string n) = 0;
    virtual int getShowPrice(const string &n) = 0;
    virtual string getCategory() = 0;
    void addShowDetails()
    {
        string name;
        string type;
        string price;
        cout << "Enter Show Name: " << endl;
        getline(cin >> ws, name);
        cout << "Enter Show Type: (Silver | Gold | Premium ): " << endl;
        getline(cin >> ws, type);
        cout << "Enter price of Show: " << endl;
        getline(cin >> ws, price);
        addShow(name, type, price);
    }
};
class Cartoon : public Shows
{
protected:
    DataAccess cartoon;
    string **cartoonShows;
    int rows;
    int columns;
    int capacity;

public:
    Cartoon(int c = 10, int cl = 3)
    {
        totalShowPerType = 6; // always less 1 because in txt file one row is extra
        columns = cl;
        rows = 1;
        capacity = c;
        cartoonShows = new string *[capacity];
        for (int i = 0; i < capacity; i++)
        {
            cartoonShows[i] = new string[cl];
        }
    }
    string getCategory()
    {
        return "Cartoon";
    }
    void getShows()
    {
        cartoonShows = cartoon.getData("cartoon.txt");
        rows = cartoon.getRows();
    }
    int getShowPrice(const string &n)
    {
        getShows();
        for (int i = 0; i < rows; i++)
        {
            if (cartoonShows[i][0] == n)
            {
                return stoi(cartoonShows[i][2]);
                break;
            }
        }
        return -1;
    }
    void setShows()
    {
        cartoon.setData(cartoonShows, rows, capacity);
        cartoon.exportData("cartoon.txt");
    }
    void displayShows()
    {
        getShows();
        for (int i = 1; i < rows; i++)
        {
            cout << "Show " << i << endl;
            for (int j = 0; j < columns; j++)
            {
                cout << cartoonShows[i][j] << " ";
            }
            cout << endl;
        }
    }
    void addShow(string n, string t, string p)
    {
        if (rows < totalShowPerType)
        {
            cartoonShows[rows][0] = n;
            cartoonShows[rows][1] = t;
            cartoonShows[rows][2] = p;
            rows++;
            setShows();
            cout << getCategory() << " Added!" << endl;
        }
        else
        {
            cout << "No more Space!" << endl;
        }
    }
    void removeShow(const string n)
    {
        getShows();
        int index = -1;
        for (int i = 0; i < rows; i++)
        {
            if (cartoonShows[i][0] == n)
            {
                index = i;
                break;
            }
        }
        if (index != -1)
        {
            for (int i = index; i < rows - 1; i++)
            {
                for (int j = 0; j < columns; j++)
                {
                    cartoonShows[i][j] = cartoonShows[i + 1][j];
                }
            }
            rows--;
            setShows();
            cout << "Show " << n << " removed! " << endl;
        }
        else
        {
            cout << "No such Show Found!" << endl;
        }
    }
};
class HollyWood : public Shows
{
protected:
    DataAccess hollywood;
    string **hollyWoodShows;
    int rows;
    int columns;
    int capacity;

public:
    HollyWood(int c = 10, int cl = 3)
    {
        totalShowPerType = 6; // always less 1 because in txt file one row is extra
        columns = cl;
        rows = 1;
        capacity = c;
        hollyWoodShows = new string *[capacity];
        for (int i = 0; i < capacity; i++)
        {
            hollyWoodShows[i] = new string[cl];
        }
    }
    string getCategory()
    {
        return "HollyWood";
    }
    void getShows()
    {
        hollyWoodShows = hollywood.getData("hollyWood.txt");
        rows = hollywood.getRows();
    }
    int getShowPrice(const string &n)
    {
        getShows();
        for (int i = 0; i < rows; i++)
        {
            if (hollyWoodShows[i][0] == n)
            {
                return stoi(hollyWoodShows[i][2]);
                break;
            }
        }
        return -1;
    }
    void setShows()
    {
        hollywood.setData(hollyWoodShows, rows, capacity);
        hollywood.exportData("hollyWood.txt");
    }
    void displayShows()
    {
        getShows();
        for (int i = 1; i < rows; i++)
        {
            cout << "Show " << i << endl;
            for (int j = 0; j < columns; j++)
            {
                cout << hollyWoodShows[i][j] << " ";
            }
            cout << endl;
        }
    }
    void addShow(string n, string t, string p)
    {
        if (rows < totalShowPerType)
        {
            hollyWoodShows[rows][0] = n;
            hollyWoodShows[rows][1] = t;
            hollyWoodShows[rows][2] = p;
            rows++;
            setShows();
            cout << getCategory() << " Added!" << endl;
        }
        else
        {
            cout << "No more Space!" << endl;
        }
    }
    void removeShow(const string n)
    {
        getShows();
        int index = -1;
        for (int i = 0; i < rows; i++)
        {
            if (hollyWoodShows[i][0] == n)
            {
                index = i;
                break;
            }
        }
        if (index != -1)
        {
            for (int i = index; i < rows - 1; i++)
            {
                for (int j = 0; j < columns; j++)
                {
                    hollyWoodShows[i][j] = hollyWoodShows[i + 1][j];
                }
            }
            rows--;
            setShows();
            cout << "Show " << n << " removed! " << endl;
        }
        else
        {
            cout << "No such Show Found!" << endl;
        }
    }
};
class BollyWood : public Shows
{
protected:
    DataAccess bollywood;
    string **bollyWoodShows;
    int rows;
    int columns;
    int capacity;

public:
    BollyWood(int c = 10, int cl = 3)
    {
        totalShowPerType = 6; // always less 1 because in txt file one row is extra
        columns = cl;
        rows = 1;
        capacity = c;
        bollyWoodShows = new string *[capacity];
        for (int i = 0; i < capacity; i++)
        {
            bollyWoodShows[i] = new string[cl];
        }
    }
    string getCategory()
    {
        return "BollyWood";
    }
    void getShows()
    {
        bollyWoodShows = bollywood.getData("bollyWood.txt");
        rows = bollywood.getRows();
    }
    int getShowPrice(const string &n)
    {
        getShows();
        for (int i = 0; i < rows; i++)
        {
            if (bollyWoodShows[i][0] == n)
            {
                return stoi(bollyWoodShows[i][2]);
                break;
            }
        }
        return -1;
    }
    void setShows()
    {
        bollywood.setData(bollyWoodShows, rows, capacity);
        bollywood.exportData("bollyWood.txt");
    }
    void displayShows()
    {
        getShows();
        for (int i = 1; i < rows; i++)
        {
            cout << "Show " << i << endl;
            for (int j = 0; j < columns; j++)
            {
                cout << bollyWoodShows[i][j] << " ";
            }
            cout << endl;
        }
    }

    void addShow(string n, string t, string p)
    {
        if (rows < totalShowPerType)
        {
            bollyWoodShows[rows][0] = n;
            bollyWoodShows[rows][1] = t;
            bollyWoodShows[rows][2] = p;
            rows++;
            setShows();
            cout << getCategory() << " Added!" << endl;
        }
        else
        {
            cout << "No more Space!" << endl;
        }
    }
    void removeShow(const string n)
    {
        getShows();
        int index = -1;
        for (int i = 0; i < rows; i++)
        {
            if (bollyWoodShows[i][0] == n)
            {
                index = i;
                break;
            }
        }
        if (index != -1)
        {
            for (int i = index; i < rows - 1; i++)
            {
                for (int j = 0; j < columns; j++)
                {
                    bollyWoodShows[i][j] = bollyWoodShows[i + 1][j];
                }
            }
            rows--;
            setShows();
            cout << "Show " << n << " removed! " << endl;
        }
        else
        {
            cout << "No such Show Found!" << endl;
        }
    }
};
class CustomerOrder
{
private:
    DataAccess order;
    int bill;
    int tickets;
    string name;
    string showName;
    string showType;
    string **orderDetails;
    int capacity;
    int rows;
    int columns;

public:
    CustomerOrder() : order(10, 5)
    {
        capacity = 10;
        rows = 1;
        columns = 5;
        orderDetails = new string *[capacity];
        for (int i = 0; i < capacity; i++)
        {
            orderDetails[i] = new string[columns];
        }
    }
    void setBill(int b) { bill = b; }
    void setTickets(int t) { tickets = t; }
    void setName(const string &n) { name = n; }
    void setShowName(const string &s) { showName = s; }
    void setShowType(const string &s) { showType = s; }

    int getBill() const { return bill; }
    int getTickets() const { return tickets; }
    string getName() const { return name; }
    string getShowName() const { return showName; }
    string getShowType() const { return showType; }
    void orderBill(string n, string sn, string st, int p, int t);
    void orderSetData()
    {
        order.setData(orderDetails, rows, capacity);
        order.exportData("customer.txt");
    }
    void orderGetData()
    {
        orderDetails = order.getData("customer.txt");
        rows = order.getRows();
    }
    void displayTotalOrders()
    {
        orderGetData();
        for (int i = 1; i < rows; i++)
        {
            cout << "Booking " << i << ": " << endl;
            for (int j = 0; j < columns; j++)
            {
                cout << orderDetails[i][j] << " ";
            }
            cout << endl;
        }
    }
};
void CustomerOrder::orderBill(string n, string sn, string st, int p, int t)
{
    if (p == -1)
    {
        cout << "No Such Show Present! " << endl;
    }
    else
    {
        name = n;
        showName = sn;
        showType = st;
        tickets = t;
        bill = p * tickets;
        cout << "\t\t\t%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%\t\t\t\n";
        cout << "\t\t\t*********************************************************\t\t\t";
        cout << "\n\t\t\t*********************************************************\t\t\t\n";
        cout << "\t\t\t*                   Your Bill is                        *\n";
        cout << "\t\t\t*********************************************************\t\t\t\n";
        cout << "\t\t\t*********************************************************\t\t\t\n";
        cout << "\t\t\t* " << name << " Booked Show                      *" << endl;
        cout << "\t\t\t* Show Type is: " << showType << " Show.                         *" << endl;
        cout << "\t\t\t* Tickets: " << tickets << endl;
        cout << "\t\t\t*********************************************************\t\t\t\n";
        cout << "\t\t\t* Your bill is                                " << bill << " PKR*" << endl;
        cout << "\t\t\t*********************************************************\t\t\t\n";
        cout << "\t\t\t%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%\t\t\t\n";

        if (rows < capacity)
        {
            capacity *= 2;
            string **temp = new string *[capacity];
            for (int i = 0; i < capacity; i++)
            {
                temp[i] = new string[columns];
            }
            for (int i = 0; i < rows; i++)
            {
                for (int j = 0; j < columns; j++)
                {
                    temp[i][j] = orderDetails[i][j];
                }
            }
            for (int i = 0; i < rows; ++i)
            {
                delete[] orderDetails[i];
            }
            delete[] orderDetails;
            orderDetails = temp;
            orderDetails[rows][0] = name;
            orderDetails[rows][1] = showName;
            orderDetails[rows][2] = showType;
            orderDetails[rows][3] = to_string(tickets);
            orderDetails[rows][4] = to_string(bill);
            for (int i = 0; i < rows; ++i)
            {
                delete[] temp[i];
            }
            delete[] temp;
            rows++;
        }
        else
        {
            orderDetails[rows][0] = name;
            orderDetails[rows][1] = showName;
            orderDetails[rows][2] = showType;
            orderDetails[rows][3] = to_string(tickets);
            orderDetails[rows][4] = to_string(bill);
            rows++;
        }
        orderSetData();
    }
}
class Employees
{
private:
    DataAccess dataEmployee;
    string **employee;
    string name;
    string employeeID;
    string salary;
    int columns;
    int rows;
    int capacity;
    int totalworkers;

public:
    Employees(int c = 10, int cl = 3)
    {
        rows = 1;
        capacity = c;
        columns = cl;
        employee = new string *[capacity];
        for (int i = 0; i < capacity; i++)
        {
            employee[i] = new string[columns];
        }
    }
    void setEmployeeName(string &n) { name = n; }
    void setEmployeeID(string id) { employeeID = id; }
    void setEmployeeSalary(string s) { salary = s; }
    string getEmployeeName() const { return name; }
    string getEmployeeID() const { return employeeID; }
    string getEmployeeSalary() const { return salary; }
    void getEmployeeData()
    {
        employee = dataEmployee.getData("employee.txt");
        rows = dataEmployee.getRows();
    }
    void setEmployeeData()
    {
        dataEmployee.setData(employee, rows, capacity);
        dataEmployee.exportData("employee.txt");
    }
    void addEmployees()
    {
        if (rows < capacity)
        {
            cout << "Enter Name: " << endl;
            getline(cin >> ws, name);
            cout << "Enter Employee ID: " << endl;
            getline(cin >> ws, employeeID);
            cout << "Enter Salary of Employee: " << endl;
            getline(cin >> ws, salary);
            employee[rows][0] = name;
            employee[rows][1] = employeeID;
            employee[rows][2] = salary;
            rows++;
            setEmployeeData();
        }
        else
        {
            cout << "Capacity Full!" << endl;
        }
    }
    void removeEmployee(const string &id)
    {
        getEmployeeData();
        int index = -1;
        for (int i = 0; i < rows; i++)
        {
            if (employee[i][1] == id)
            {
                index = i;
                break;
            }
        }
        if (index != -1)
        {
            for (int i = index; i < rows - 1; i++)
            {
                for (int j = 0; j < columns; j++)
                {
                    employee[i][j] = employee[i + 1][j];
                }
            }
            rows--;
            setEmployeeData();
        }
        else
        {
            cout << "No such Employee Found!" << endl;
        }
    }
    void displayEmployees()
    {
        getEmployeeData();
        for (int i = 1; i < rows; i++)
        {
            cout << "Employee " << i << ": " << endl;
            for (int j = 0; j < columns; j++)
            {
                cout << *(*(employee + i) + j) << " ";
            }
            cout << endl;
        }
    }
};
class TheatreManagementSystem
{
private:
    CustomerOrder o;
    Cartoon c;
    HollyWood h;
    BollyWood b;
    Employees e;

public:
    void adminPanel();
    void customerPanel();
    void adminEmployeeManage()
    {
        string *id = new string;
        char choice;
        do
        {
            cout << "\t\t\t****************************************\t\t\t\n";
            cout << "\t\t\t%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%\t\t\t\n";
            cout << "\t\t\t\t\t1. ADD EMPLOYEE \n";
            cout << "\t\t\t\t\t2. DISPLAY EMPLOYEES \n";
            cout << "\t\t\t\t\t3. REMOVE \n";
            cout << "\t\t\t\t\t0. RETURN \n";
            cout << "\t\t\t****************************************\t\t\t\n";
            cout << "\t\t\t%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%\t\t\t\n";
            choice = getch();
            switch (choice)
            {
            case '0':
                cout << "Return! " << endl;
                break;
            case '1':
                e.addEmployees();
                break;
            case '2':
                e.displayEmployees();
                break;
            case '3':
                cout << "Enter Employee ID: " << endl;
                getline(cin >> ws, *id);
                e.removeEmployee(*id);
                delete id;
                break;
            default:
                cout << "ERROR!" << endl;
                break;
            }
        } while (choice != '0');
    }

    void adminShowsChange()
    {
        cout << "\t\t\t****************************************\t\t\t\n";
        cout << "\t\t\t%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%\t\t\t\n";
        cout << "\t\t\t\t\t1. ADD SHOW \n";
        cout << "\t\t\t\t\t2. DISPLAY SHOWS \n";
        cout << "\t\t\t\t\t3. REMOVE SHOWS \n";
        cout << "\t\t\t\t\t0. RETURN \n";
        cout << "\t\t\t****************************************\t\t\t\n";
        cout << "\t\t\t%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%\t\t\t\n";
    }
    void manageCartoon();
    void manageHollyWood();
    void manageBollyWood();
    void billingInput();
    void manageShows()
    {
        char choice;
        do
        {
            input();
            choice = getch();
            system("cls");
            switch (choice)
            {
            case '0':
                cout << "Return! " << endl;
                break;
            case '1':
                manageCartoon();
                break;
            case '2':

                manageHollyWood();
                break;
            case '3':

                manageBollyWood();
                break;
            default:
                cout << "ERROR!" << endl;
                break;
            }
        } while (choice != '0');
    }
};
void TheatreManagementSystem::billingInput()
{
    string name;
    string showName;
    int numTickets;
    char choice;
    do
    {
        input();
        choice = getch();
        switch (choice)
        {
        case '0':
            cout << "Return! " << endl;
            break;
        case '1':
            c.displayShows();
            cout << "Enter Your Name: " << endl;
            getline(cin >> ws, name);
            cout << "Enter Cartoon name: " << endl;
            getline(cin >> ws, showName);
            cout << "Enter number of Tickets: " << endl;
            cin >> numTickets;
            o.orderBill(name, showName, "Cartoon", c.getShowPrice(showName), numTickets);
            break;
        case '2':
            h.displayShows();
            cout << "Enter Your Name: " << endl;
            getline(cin >> ws, name);
            cout << "Enter HollyWood Movies name: " << endl;
            getline(cin >> ws, showName);
            cout << "Enter number of Tickets: " << endl;
            cin >> numTickets;
            o.orderBill(name, showName, "HollWood", h.getShowPrice(showName), numTickets);
            break;
        case '3':
            b.displayShows();
            cout << "Enter Your Name: " << endl;
            getline(cin >> ws, name);
            cout << "Enter BollyWood name: " << endl;
            getline(cin >> ws, showName);
            cout << "Enter number of Tickets: " << endl;
            cin >> numTickets;
            o.orderBill(name, showName, "BollyWood", b.getShowPrice(showName), numTickets);
            break;
        default:
            cout << "ERROR!" << endl;
            break;
        }
    } while (choice != '0');
}
void TheatreManagementSystem::customerPanel()
{
    char choice;
    do
    {
        cout << "\t\t\t****************************************\t\t\t\n";
        cout << "\t\t\t%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%\t\t\t\n";
        cout << "\t\t\t\t\t1.DISPLAY All SHOWS \n";
        cout << "\t\t\t\t\t2.BUY TICKETS \n";
        cout << "\t\t\t\t\t0.Return \n";
        cout << "\t\t\t****************************************\t\t\t\n";
        cout << "\t\t\t%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%\t\t\t\n";
        choice = getch();
        system("cls");
        switch (choice)
        {
        case '1':
            cout << "Cartoons: " << endl;
            c.displayShows();
            cout << "HollyWood: " << endl;
            h.displayShows();
            cout << "BollyWood: " << endl;
            b.displayShows();
            break;
        case '2':
            billingInput();
            break;
        default:
            cout << "Invalid Input!" << endl;
            break;
        }
    } while (choice != '0');
}
void TheatreManagementSystem::manageHollyWood()
{
    string name;
    char choice;
    do
    {
        adminShowsChange();
        choice = getch();
        system("cls");
        switch (choice)
        {
        case '0':
            cout << "Return! " << endl;
            break;
        case '1':
            h.addShowDetails();
            break;
        case '2':
            h.displayShows();
            break;
        case '3':
            cout << "Enter Show Name: " << endl;
            getline(cin >> ws, name);
            h.removeShow(name);
            break;
        default:
            cout << "Error! " << endl;
            break;
        }
    } while (choice != '0');
}
void TheatreManagementSystem::manageBollyWood()
{
    string name;
    char choice;
    do
    {
        adminShowsChange();
        choice = getch();
        system("cls");
        switch (choice)
        {
        case '0':
            cout << "Return! " << endl;
            break;
        case '1':
            b.addShowDetails();
            break;
        case '2':
            b.displayShows();
            break;
        case '3':
            cout << "Enter Show Name: " << endl;
            getline(cin >> ws, name);
            b.removeShow(name);
            break;
        default:
            cout << "Error! " << endl;
            break;
        }
    } while (choice != '0');
}
void TheatreManagementSystem::manageCartoon()
{
    string name;
    char choice;
    do
    {
        adminShowsChange();
        choice = getch();
        system("cls");
        switch (choice)
        {
        case '0':
            cout << "Return! " << endl;
            break;
        case '1':
            c.addShowDetails();
            break;
        case '2':
            c.displayShows();
            break;
        case '3':
            cout << "Enter Show Name: " << endl;
            getline(cin >> ws, name);
            c.removeShow(name);
            break;
        default:
            cout << "Error! " << endl;
            break;
        }
    } while (choice != '0');
}

void TheatreManagementSystem::adminPanel()
{
    const char *correctPassword = "Mohib Ali";
    const int maxPasswordLength = 100;

    char *password = new char[maxPasswordLength];
    char passCharacter;
    int length = 0;
    int tries = 1;
    do
    {
        system("cls");
        cout << "Enter Password: " << endl;
        length = 0;

        while (true)
        {
            passCharacter = getch();
            if (passCharacter == '\r')
            {
                break;
            }
            password[length++] = passCharacter;
            cout << "*";
        }
        cout << endl;
        password[length] = '\0';
        if (strcmp(password, correctPassword) != 0)
        {
            cout << "\nIncorrect Password! Try again.(Press Enter)" << endl;
            tries++;
            getch();
            system("cls");
        }
    } while (strcmp(password, correctPassword) != 0 && tries <= 3);

    if (strcmp(password, correctPassword) == 0)
    {
        system("cls");
        char choice;
        do
        {
            cout << "\t\t\t****************************************\t\t\t\n";
            cout << "\t\t\t%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%\t\t\t\n";
            cout << "\t\t\t\t\t1.Manage SHOWS \n";
            cout << "\t\t\t\t\t2.Manage EMPLOYEE \n";
            cout << "\t\t\t\t\t3.Display Bills \n";
            cout << "\t\t\t\t\t0.Return \n";
            cout << "\t\t\t****************************************\t\t\t\n";
            cout << "\t\t\t%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%\t\t\t\n";
            choice = getch();
            system("cls");
            switch (choice)
            {
            case '0':
                cout << "Return! " << endl;
                break;
            case '1':
                manageShows();
                break;
            case '2':
                adminEmployeeManage();
                break;
            case '3':
                o.displayTotalOrders();
                break;
            default:
                cout << "Invalid Error!" << endl;
                break;
            }

        } while (choice != '0');
    }
    else
    {
        cout << "\t\t\t%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%\t\t\t\n";
        cout << "\n\t\t\tToo many incorrect attempts. Exiting the loop." << endl;
        cout << "\t\t\t\tPress Enter to go to Main Menu! " << endl;
        cout << "\t\t\t%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%\t\t\t\n";
        getch();
    }
    delete[] password;
}
void displayPage()
{
    cout << endl
         << endl;
    cout << "\t\t\t****************************************\t\t\t\n";
    cout << "\t\t\t\tWelcome to Universal Cinema\t\t\t\t\n";
    cout << "\t\t\t****************************************\t\t\t\n";
    cout << "\t\t\t----------------------------------------\t\t\t\n";
    cout << "\t\t\t   Press Any key to go to main menu \t\t\n";
    cout << "\t\t\t----------------------------------------\t\t\t\n";
    getche();
    system("cls");
}

int main()
{
    TheatreManagementSystem universalCinema;
    displayPage();
    cout << " System Run ";
    for (int i = 0; i < 5; i++)
    {
        cout << ".";
        Sleep(500);
    }
    cout << endl;
    char choice;
    do
    {
        system("cls");
        cout << "\t\t\t%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%\t\t\t\n";
        cout << "\t\t\t****************************************\t\t\t\n";
        cout << "\t\t\t\t1. Admin Panel\n";
        cout << "\t\t\t\t2. Customer Panel\n";
        cout << "\t\t\t\t0. Exit\n";
        cout << "\t\t\t****************************************\t\t\t\n";
        cout << "\t\t\t%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%\t\t\t\n";
        choice = getch();
        switch (choice)
        {
        case '0':
            system("cls");
            cout << "\t\t\t%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%\t\t\t\n";
            cout << "\t\t\t****************************************\t\t\t\n";
            cout << "\t\t\t****************************************\t\t\t\n";
            cout << "\t\t\t\t   Thanks For coming!\t\t\t\n";
            cout << "\t\t\t****************************************\t\t\t\n";
            cout << "\t\t\t****************************************\t\t\t\n";
            cout << "\t\t\t%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%\t\t\t\n";
            break;
        case '1':
            universalCinema.adminPanel();
            break;
        case '2':
            universalCinema.customerPanel();
            break;
        default:
            break;
        }
    } while (choice != '0');

    return 0;
}
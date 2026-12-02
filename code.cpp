
Car cars[MAX_CARS];
Rental rentals[MAX_RENTALS];

int carCount = 0;
int rentalCount = 0;

HANDLE consoleHandle = GetStdHandle(STD_OUTPUT_HANDLE);
bool cancelAction = false;

// COLOR FUNCTION

void setColor(int color)
{
    SetConsoleTextAttribute(consoleHandle, color);
}

// CLEAR SCREEN

void clearScreen()
{
    system("cls");
}

// PAUSE SCREEN

void pauseScreen()
{
    setColor(11);
    cout << "\nPress any key to return to the main menu...";
    _getch();
    setColor(7);
}

// INPUT FUNCTION WITH ESC SUPPORT

string readInputLine()
{
    string input;

    while (true)
    {
        int key = _getch();

        if (key == 27)
        {
            cancelAction = true;
            cout << "\nOperation cancelled. Returning to menu...\n";
            return "";
        }

        else if (key == 13)
        {
            cout << endl;
            return input;
        }

        else if (key == 8)
        {
            if (!input.empty())
            {
                input.pop_back();
                cout << "\b \b";
            }
        }

        else if (key >= 32 && key <= 126)
        {string readInputLine()
{
    string input;

    while (true)
    {
        int key = _getch();

        if (key == 27)
        {
            cancelAction = true;
            cout << "\nOperation cancelled. Returning to menu...\n";
            return "";
        }

        else if (key == 13)
        {
            cout << endl;
            return input;
        }

        else if (key == 8)
        {
            if (!input.empty())
            {
                input.pop_back();
                cout << "\b \b";
            }
        }

        else if (key >= 32 && key <= 126)
        {
            input += static_cast<char>(key);
            cout << static_cast<char>(key);
        }
    }
}

// INPUT FUNCTIONS

// Removes extra spaces from the beginning and end of text.
string trim(string text)
{
    size_t first = text.find_first_not_of(" \t\r\n");
    if (first == string::npos)
        return "";

    size_t last = text.find_last_not_of(" \t\r\n");
    return text.substr(first, last - first + 1);
}

int getInt(string message)
{
    int value;
    string input;

    while (true)
    {
        cout << message;
        input = readInputLine();

        if (cancelAction)
            return -999999;

        stringstream ss(input);
        if (ss >> value && ss.eof())
            return value;

        cout << "Invalid input! Enter a whole number.\n";
    }
}
double getDouble(string message)
{
    double value;
    string input;

    while (true)
    {
        cout << message;
        input = readInputLine();

        if (cancelAction)
            return -1;

        stringstream ss(input);
        if (ss >> value && ss.eof() && value > 0 && isfinite(value))
            return value;

        cout << "Enter a valid amount greater than zero!\n";
    }
}

string getText(string message)
{
    string value;

    while (true)
    {
        cout << message;
        value = trim(readInputLine());

        if (cancelAction)
            return "";

        if (!value.empty() && value.find('|') == string::npos)
            return value;

        cout << "Input cannot be empty or contain the | character. Try again.\n";
    }
}

// Splits a saved record into fields and checks that it has the expected count.
bool splitRecord(const string& line, vector<string>& fields, int expectedFields)
{
    fields.clear();
    string field;
    stringstream ss(line);

    while (getline(ss, field, '|'))
        fields.push_back(field);

    return fields.size() == static_cast<size_t>(expectedFields);
}

bool parseIntValue(const string& text, int& value)
{
    stringstream ss(text);
    return (ss >> value) && ss.eof();
}

bool parseDoubleValue(const string& text, double& value)
    }

    file.close();
}

void saveRentals()
{
    ofstream file("rentals.txt");

    if (!file)
    {
        cout << "Error saving rental records!\n";
        return;
    }

    for (int i = 0; i < rentalCount; i++)
    {
        file << rentals[i].carID << "|"
            << rentals[i].customer << "|"
            << rentals[i].days << "|"
            << rentals[i].total << "|"
            << rentals[i].active << endl;
    }

    file.close();
}

void loadData()
{
    // Vector is used temporarily to validate records before copying them
    // into the fixed-size arrays required by this project.
    vector<Car> loadedCars;
    vector<Rental> loadedRentals;
    string line;
    vector<string> fields;

    ifstream file("cars.txt");
    while (getline(file, line))
    {
        Car car;
        int availableValue;

        if (!splitRecord(line, fields, 5) ||
            !parseIntValue(fields[0], car.id) ||
            !parseDoubleValue(fields[3], car.price) ||
            !parseIntValue(fields[4], availableValue) ||
            car.id <= 0 || car.price <= 0 ||
            (availableValue != 0 && availableValue != 1) ||
            trim(fields[1]).empty() || trim(fields[2]).empty())
        {
            cout << "Warning: Skipping an invalid car record in cars.txt.\n";
            continue;
        }

        // Do not load duplicate car IDs.
        bool duplicate = false;
        for (size_t i = 0; i < loadedCars.size(); i++)
        {
            if (loadedCars[i].id == car.id)
            {
                duplicate = true;
                break;
            }
        }

        if (duplicate || loadedCars.size() >= MAX_CARS)
        {
            cout << "Warning: A duplicate or extra car record was skipped.\n";
            continue;
        }

        car.brand = trim(fields[1]);
        car.model = trim(fields[2]);
        car.available = (availableValue == 1);
        loadedCars.push_back(car);
    }
        if (loadedRentals.size() >= MAX_RENTALS)
        {
            cout << "Warning: Rental record limit reached; extra records skipped.\n";
            break;
        }

        rental.customer = trim(fields[1]);
        rental.active = (activeValue == 1);
        loadedRentals.push_back(rental);
    }
    rentalFile.close();

    // Copy only validated records into the program's arrays.
    for (size_t i = 0; i < loadedCars.size(); i++)
        cars[carCount++] = loadedCars[i];

    for (size_t i = 0; i < loadedRentals.size(); i++)
        rentals[rentalCount++] = loadedRentals[i];
}

// SEARCH FUNCTION

int findCar(int id)
{
    for (int i = 0; i < carCount; i++)
    {
        if (cars[i].id == id)
            return i;
    }

    return -1;
}

// MAIN MENU

int mainMenu()
{
    string options[10] =
    {
        "Add New Car",
        "View All Cars",
        "Search Car",
        "Rent a Car",
        "Return a Car",
        "Update Car",
        "Delete Car",
        "View Rental Records",
        "Sort Cars by Daily Rent",
        "Exit"
    };

    int selected = 0;

    while (true)
    {
        clearScreen();

        int availableCount = 0;
        int rentedCount = 0;

        for (int i = 0; i < carCount; i++)
        {
            if (cars[i].available)
                availableCount++;
            else
                rentedCount++;
        }

        setColor(11);
        cout << "====================================================\n";
        cout << "             CAR RENTAL MANAGEMENT SYSTEM\n";
        cout << "====================================================\n";

        setColor(14);
        cout << "  TOTAL CARS: " << carCount << "       ";

        setColor(10);
        cout << "AVAILABLE: " << availableCount << "       ";
        {
            setColor(7);
            return 10;
        }
    }
}

// ADD CAR

void addCar()
{
    if (carCount >= MAX_CARS)
    {
        cout << "Car storage is full!\n";
        return;
    }

    int id = getInt("Enter Car ID: ");

    if (cancelAction)
        return;

    if (id <= 0 || findCar(id) != -1)
    {
        cout << "Invalid or duplicate Car ID!\n";
        return;
    }

    cars[carCount].id = id;

    cars[carCount].brand = getText("Enter Brand: ");

    if (cancelAction)
        return;

    cars[carCount].model = getText("Enter Model: ");

    if (cancelAction)
        return;

    cars[carCount].price = getDouble("Enter Daily Rent: ");

    if (cancelAction)
        return;

    cars[carCount].available = true;

    carCount++;

    saveCars();

    setColor(10);        setColor(7);
    }

    cout << "-------------------------------------------------------------\n";

    pauseScreen();
}

// SEARCH CAR

void searchCar()
{
    int id = getInt("Enter Car ID to search: ");

    if (cancelAction)
        return;

    int index = findCar(id);

    if (index == -1)
    {
        cout << "Car not found!\n";
        return;
    }

    cout << "\nCar Found!\n";

    cout << "Brand: " << cars[index].brand << endl;
    cout << "Model: " << cars[index].model << endl;
    cout << "Daily Rent: " << cars[index].price << endl;

    cout << "Status: ";

    if (cars[index].available)
    {
        setColor(10);
        cout << "AVAILABLE\n";
    }
    else
    {
        setColor(12);
        cout << "RENTED\n";
    }

    setColor(7);
}

// RENT CAR

void rentCar()
{
    if (rentalCount >= MAX_RENTALS)
    {
        cout << "Rental record storage is full!\n";
        return;
    }

    int id = getInt("Enter Car ID: ");

    if (cancelAction)
          if (index == -1)
    {
        cout << "Car not found!\n";
        return;
    }

    if (!cars[index].available)
    {
        cout << "This car is already rented!\n";
        return;
    }

    string name = getText("Enter Customer Name: ");

    if (cancelAction)
        return;

    int days = getInt("Enter Rental Days: ");

    if (cancelAction)
        return;

    if (days <= 0)
    {
        cout << "Invalid rental days!\n";
        return;
    }

    double total = cars[index].price * days;

    rentals[rentalCount].carID = id;
    rentals[rentalCount].customer = name;
    rentals[rentalCount].days = days;
    rentals[rentalCount].total = total;
    rentals[rentalCount].active = true;

    rentalCount++;

    cars[index].available = false;

    saveCars();
    saveRentals();

    setColor(10);
    cout << "\nCar rented successfully!\n";
    setColor(7);

    cout << "Customer: " << name << endl;
    cout << "Total Amount: " << total << endl;
}

// RETURN CAR

void returnCar()
{
    int id = getInt("Enter Car ID to return: ");

    if (cancelAction)
        return;

    int index = findCar(id);

    if (index == -1)
    {
        cout << "Car not found!\n";
        return;
    }

    if (cars[index].available)
    {
        cout << "This car is not currently rented!\n";
        return;
    }

    for (int i = 0; i < rentalCount; i++)
    {
        if (rentals[i].carID == id && rentals[i].active)
        {
            rentals[i].active = false;
            break;
        }
    }

    cars[index].available = true;

    saveCars();
    saveRentals();

    setColor(10);
    cout << "Car returned successfully!\n";
    setColor(7);
}
{
    int id = getInt("Enter Car ID to update: ");

    if (cancelAction)
        return;

    int index = findCar(id);

    if (index == -1)
    {
        cout << "Car not found!\n";
        return;
    }

    // Keep new values in temporary variables so ESC cancels the whole update.
    string newBrand = getText("Enter New Brand: ");
    if (cancelAction)
        return;

    string newModel = getText("Enter New Model: ");
    if (cancelAction)
        return;

    double newPrice = getDouble("Enter New Daily Rent: ");
    if (cancelAction)
        return;

    // Commit changes only after every input has been accepted.
    cars[index].brand = newBrand;
    cars[index].model = newModel;
    cars[index].price = newPrice;

    saveCars();

    setColor(10);
    cout << "Car updated successfully!\n";
    setColor(7);
}

// DELETE CAR

void deleteCar()
{
    int id = getInt("Enter Car ID to delete: ");

    if (cancelAction)
        return;

    int index = findCar(id);

    if (index == -1)
    {
        cout << "Car not found!\n";
        return;
    }

    if (!cars[index].available)
    {
        cout << "Return the car before deleting it!\n";
        return;
    }

    for (int i = index; i < carCount - 1; i++)
    {
        cars[i] = cars[i + 1];
    }

    carCount--;

    saveCars();

    setColor(10);
    cout << "Car deleted successfully!\n";
    setColor(7);
}

// RENTAL RECORDS

void viewRentals()
{
    if (rentalCount == 0)
    {
        cout << "No rental records found!\n";
        pauseScreen();
        return;
    }

    cout << "\n========== RENTAL RECORDS ==========\n";

    for (int i = 0; i < rentalCount; i++)
    {
        cout << "\nCustomer: " << rentals[i].customer;
        cout << "\nCar ID: " << rentals[i].carID;
        cout << "\nDays: " << rentals[i].days;
        cout << "\nTotal: " << rentals[i].total;
        cout << "\nStatus: ";

        if (rentals[i].active)
        {
            setColor(10);
            cout << "Active\n";
        }
        else
        {
            setColor(8);
            cout << "Completed\n";
        }

        setColor(7);
    }

    pauseScreen();
}

// SORT CARS

void sortCars()
{
    if (carCount == 0)
    {
        cout << "No cars to sort!\n";
        pauseScreen();
        return;
    }

    for (int i = 0; i < carCount - 1; i++)
    {
        for (int j = 0; j < carCount - i - 1; j++)
        {
            if (cars[j].price > cars[j + 1].price)
            {
                Car temp = cars[j];
                cars[j] = cars[j + 1];
                cars[j + 1] = temp;
            }
        }
    }

    cout << "\nCars sorted by daily rent!\n";

    saveCars();

    displayCars();
}

// MAIN FUNCTION

int main()
{
    loadData();

    while (true)
    {
        cancelAction = false;

        int choice = mainMenu();

        clearScreen();

        switch (choice)
        {
        case 1:
            addCar();
            break;

        case 2:
            displayCars();
            break;

        case 3:
            searchCar();
            break;

        case 4:
            rentCar();
            break;

        case 5:
            returnCar();
            break;

        case 6:
            updateCar();
            break;

        case 7:
            deleteCar();
            break;

        case 8:
            viewRentals();
            break;

        case 9:
            sortCars();
            break;

        case 10:
            clearScreen();

            setColor(10);
            cout << "\nThank you for using Car Rental Management System!\n";

            setColor(7);

            return 0;
        }

        if (choice != 2 && choice != 8 && choice != 9 && !cancelAction)
            pauseScreen();
    }

    return 0;
}

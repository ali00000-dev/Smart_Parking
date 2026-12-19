#include "DataStorage.h"
#include <fstream>
#include <iomanip>
#include <sstream>

DataStorage::DataStorage(const string& prefix)
{
    filePrefix = prefix;
}

// Wrap fields containing commas, quotes, or line breaks per RFC-4180
string DataStorage::escapeCsv(const string& value) const
{
    bool needsQuotes = false;
    for (size_t i = 0; i < value.size(); i++)
    {
        if (value[i] == ',' || value[i] == '"' ||
            value[i] == '\n' || value[i] == '\r')
        {
            needsQuotes = true;
            break;
        }
    }

    if (!needsQuotes)
    {
        return value;
    }

    string escaped = "\"";
    for (size_t i = 0; i < value.size(); i++)
    {
        if (value[i] == '"')
        {
            escaped += "\"\"";
        }
        else
        {
            escaped += value[i];
        }
    }
    escaped += "\"";
    return escaped;
}

// Parse one CSV line, preserving commas and escaped quotes inside quoted fields
vector<string> DataStorage::parseCsvLine(const string& line) const
{
    vector<string> fields;
    string current = "";
    bool inQuotes = false;

    for (size_t i = 0; i < line.size(); i++)
    {
        char c = line[i];
        if (inQuotes)
        {
            if (c == '"')
            {
                if (i + 1 < line.size() && line[i + 1] == '"')
                {
                    current += '"';
                    i++;
                }
                else
                {
                    inQuotes = false;
                }
            }
            else
            {
                current += c;
            }
        }
        else
        {
            if (c == '"')
            {
                inQuotes = true;
            }
            else if (c == ',')
            {
                fields.push_back(current);
                current = "";
            }
            else if (c != '\r')
            {
                current += c;
            }
        }
    }

    fields.push_back(current);
    return fields;
}

string DataStorage::formatAmount(double amount) const
{
    ostringstream oss;
    oss << fixed << setprecision(2) << amount;
    return oss.str();
}

// Extract the numeric suffix from IDs formatted like "PRM-12" -> 12
int DataStorage::extractIdNumber(const string& id) const
{
    size_t dashPos = id.rfind('-');
    if (dashPos == string::npos || dashPos + 1 >= id.size())
    {
        return 0;
    }

    try
    {
        return stoi(id.substr(dashPos + 1));
    }
    catch (...)
    {
        return 0;
    }
}

string DataStorage::permitStatusToString(PermitStatus status) const
{
    if (status == PERMIT_APPROVED) return "Approved";
    if (status == PERMIT_REVOKED) return "Revoked";
    if (status == PERMIT_EXPIRED) return "Expired";
    return "Pending";
}

PermitStatus DataStorage::stringToPermitStatus(const string& text) const
{
    if (text == "Approved") return PERMIT_APPROVED;
    if (text == "Revoked") return PERMIT_REVOKED;
    if (text == "Expired") return PERMIT_EXPIRED;
    return PERMIT_PENDING;
}

string DataStorage::spaceStatusToString(SpaceStatus status) const
{
    if (status == SPACE_OCCUPIED) return "Occupied";
    return "Available";
}

SpaceStatus DataStorage::stringToSpaceStatus(const string& text) const
{
    if (text == "Occupied") return SPACE_OCCUPIED;
    return SPACE_AVAILABLE;
}

string DataStorage::passStatusToString(PassStatus status) const
{
    if (status == PASS_REVOKED) return "Revoked";
    if (status == PASS_EXPIRED) return "Expired";
    return "Active";
}

PassStatus DataStorage::stringToPassStatus(const string& text) const
{
    if (text == "Revoked") return PASS_REVOKED;
    if (text == "Expired") return PASS_EXPIRED;
    return PASS_ACTIVE;
}

string DataStorage::violationStatusToString(ViolationStatus status) const
{
    if (status == VIOLATION_RESOLVED) return "Resolved";
    return "Open";
}

ViolationStatus DataStorage::stringToViolationStatus(const string& text) const
{
    if (text == "Resolved") return VIOLATION_RESOLVED;
    return VIOLATION_OPEN;
}

string DataStorage::fineStatusToString(FineStatus status) const
{
    if (status == FINE_PAID) return "Paid";
    if (status == FINE_WAIVED) return "Waived";
    return "Unpaid";
}

FineStatus DataStorage::stringToFineStatus(const string& text) const
{
    if (text == "Paid") return FINE_PAID;
    if (text == "Waived") return FINE_WAIVED;
    return FINE_UNPAID;
}

string DataStorage::paymentStatusToString(PaymentStatus status) const
{
    if (status == PAYMENT_REFUNDED) return "Refunded";
    return "Completed";
}

PaymentStatus DataStorage::stringToPaymentStatus(const string& text) const
{
    if (text == "Refunded") return PAYMENT_REFUNDED;
    return PAYMENT_COMPLETED;
}

bool DataStorage::saveUsers(const UserService& userService) const
{
    ofstream file(filePrefix + "users.csv");
    if (!file.is_open())
    {
        return false;
    }

    file << "userId,role,name,email,passwordHash,active,roleSpecificId,department\n";
    const vector<User*>& users = userService.getAllUsers();

    for (int i = 0; i < (int)users.size(); i++)
    {
        const User* u = users[i];
        string role = u->getRoleName();
        string roleSpecificId = "";
        string department = "";

        const Student* student = dynamic_cast<const Student*>(u);
        const Staff* staff = dynamic_cast<const Staff*>(u);
        const SecurityOfficer* officer = dynamic_cast<const SecurityOfficer*>(u);
        const Administrator* admin = dynamic_cast<const Administrator*>(u);

        if (student != NULL)
        {
            roleSpecificId = student->getStudentId();
            department = student->getDepartment();
        }
        else if (staff != NULL)
        {
            roleSpecificId = staff->getEmployeeId();
            department = staff->getDepartment();
        }
        else if (officer != NULL)
        {
            roleSpecificId = officer->getOfficerId();
        }
        else if (admin != NULL)
        {
            roleSpecificId = admin->getAdminId();
        }

        file << escapeCsv(u->getUserId()) << ","
             << escapeCsv(role) << ","
             << escapeCsv(u->getName()) << ","
             << escapeCsv(u->getEmail()) << ","
             << escapeCsv(u->getPasswordHash()) << ","
             << (u->isActive() ? "1" : "0") << ","
             << escapeCsv(roleSpecificId) << ","
             << escapeCsv(department) << "\n";
    }

    return file.good();
}

bool DataStorage::saveVehicles(const UserService& userService) const
{
    ofstream file(filePrefix + "vehicles.csv");
    if (!file.is_open())
    {
        return false;
    }

    file << "vehicleId,ownerUserId,plateNumber,make,model\n";
    const vector<User*>& users = userService.getAllUsers();

    for (int i = 0; i < (int)users.size(); i++)
    {
        const CampusMember* member = dynamic_cast<const CampusMember*>(users[i]);
        if (member == NULL)
        {
            continue;
        }

        const vector<Vehicle>& vehicles = member->getVehicles();
        for (int j = 0; j < (int)vehicles.size(); j++)
        {
            file << escapeCsv(vehicles[j].getVehicleId()) << ","
                 << escapeCsv(member->getUserId()) << ","
                 << escapeCsv(vehicles[j].getPlateNumber()) << ","
                 << escapeCsv(vehicles[j].getMake()) << ","
                 << escapeCsv(vehicles[j].getModel()) << "\n";
        }
    }

    return file.good();
}

bool DataStorage::savePermits(const PermitService& permitService) const
{
    ofstream file(filePrefix + "permits.csv");
    if (!file.is_open())
    {
        return false;
    }

    file << "permitId,vehicleId,issueDate,expiryDate,status,spaceId,revokeReason\n";
    const vector<ParkingPermit>& permits = permitService.getPermits();

    for (int i = 0; i < (int)permits.size(); i++)
    {
        file << escapeCsv(permits[i].getPermitId()) << ","
             << escapeCsv(permits[i].getVehicleId()) << ","
             << escapeCsv(permits[i].getIssueDate()) << ","
             << escapeCsv(permits[i].getExpiryDate()) << ","
             << escapeCsv(permitStatusToString(permits[i].getStatus())) << ","
             << escapeCsv(permits[i].getSpaceId()) << ","
             << escapeCsv(permits[i].getRevokeReason()) << "\n";
    }

    return file.good();
}

bool DataStorage::saveVisitorPasses(const PermitService& permitService) const
{
    ofstream file(filePrefix + "visitor_passes.csv");
    if (!file.is_open())
    {
        return false;
    }

    file << "passId,visitorName,vehiclePlate,validUntil,status,spaceId\n";
    const vector<VisitorPass>& passes = permitService.getVisitorPasses();

    for (int i = 0; i < (int)passes.size(); i++)
    {
        file << escapeCsv(passes[i].getPassId()) << ","
             << escapeCsv(passes[i].getVisitorName()) << ","
             << escapeCsv(passes[i].getVehiclePlate()) << ","
             << escapeCsv(passes[i].getValidUntil()) << ","
             << escapeCsv(passStatusToString(passes[i].getStatus())) << ","
             << escapeCsv(passes[i].getSpaceId()) << "\n";
    }

    return file.good();
}

bool DataStorage::saveSpaces(const GateService& gateService) const
{
    ofstream file(filePrefix + "spaces.csv");
    if (!file.is_open())
    {
        return false;
    }

    file << "spaceId,zone,spaceType,status\n";
    const vector<ParkingSpace>& spaces = gateService.getSpaces();

    for (int i = 0; i < (int)spaces.size(); i++)
    {
        SpaceStatus status = spaces[i].checkAvailability()
                                 ? SPACE_AVAILABLE
                                 : SPACE_OCCUPIED;
        file << escapeCsv(spaces[i].getSpaceId()) << ","
             << escapeCsv(spaces[i].getZone()) << ","
             << escapeCsv(spaces[i].getSpaceType()) << ","
             << escapeCsv(spaceStatusToString(status)) << "\n";
    }

    return file.good();
}

bool DataStorage::saveViolations(const EnforcementService& enforcementService) const
{
    ofstream file(filePrefix + "violations.csv");
    if (!file.is_open())
    {
        return false;
    }

    file << "violationId,vehicleId,dateTime,reason,status\n";
    const vector<Violation>& violations = enforcementService.getAllViolations();

    for (int i = 0; i < (int)violations.size(); i++)
    {
        file << escapeCsv(violations[i].getViolationId()) << ","
             << escapeCsv(violations[i].getVehicleId()) << ","
             << escapeCsv(violations[i].getDateTime()) << ","
             << escapeCsv(violations[i].getReason()) << ","
             << escapeCsv(violationStatusToString(violations[i].getStatus())) << "\n";
    }

    return file.good();
}

bool DataStorage::saveFines(const EnforcementService& enforcementService) const
{
    ofstream file(filePrefix + "fines.csv");
    if (!file.is_open())
    {
        return false;
    }

    file << "fineId,amount,issueDate,status,vehicleId,violationId,waiveReason\n";
    const vector<Fine>& fines = enforcementService.getAllFines();

    for (int i = 0; i < (int)fines.size(); i++)
    {
        file << escapeCsv(fines[i].getFineId()) << ","
             << formatAmount(fines[i].getAmount()) << ","
             << escapeCsv(fines[i].getIssueDate()) << ","
             << escapeCsv(fineStatusToString(fines[i].getStatus())) << ","
             << escapeCsv(fines[i].getVehicleId()) << ","
             << escapeCsv(fines[i].getViolationId()) << ","
             << escapeCsv(fines[i].getWaiveReason()) << "\n";
    }

    return file.good();
}

bool DataStorage::savePayments(const EnforcementService& enforcementService) const
{
    ofstream file(filePrefix + "payments.csv");
    if (!file.is_open())
    {
        return false;
    }

    file << "paymentId,amount,paymentDate,method,status,fineId\n";
    const vector<Payment>& payments = enforcementService.getAllPayments();

    for (int i = 0; i < (int)payments.size(); i++)
    {
        file << escapeCsv(payments[i].getPaymentId()) << ","
             << formatAmount(payments[i].getAmount()) << ","
             << escapeCsv(payments[i].getPaymentDate()) << ","
             << escapeCsv(payments[i].getMethod()) << ","
             << escapeCsv(paymentStatusToString(payments[i].getStatus())) << ","
             << escapeCsv(payments[i].getFineId()) << "\n";
    }

    return file.good();
}

bool DataStorage::loadUsers(UserService& userService)
{
    ifstream file(filePrefix + "users.csv");
    if (!file.is_open())
    {
        return false;
    }

    string line = "";
    getline(file, line); // Skip header row

    while (getline(file, line))
    {
        if (line.empty() || line == "\r")
        {
            continue;
        }

        vector<string> fields = parseCsvLine(line);
        if (fields.size() < 8 || fields[0].empty())
        {
            continue;
        }

        string userId = fields[0];
        string role = fields[1];
        string name = fields[2];
        string email = fields[3];
        string passwordHash = fields[4];
        bool active = (fields[5] == "1" || fields[5] == "true");
        string roleSpecificId = fields[6];
        string department = fields[7];

        User* user = NULL;
        if (role == "Student")
        {
            user = new Student(userId, name, email, "", roleSpecificId, department);
        }
        else if (role == "Staff")
        {
            user = new Staff(userId, name, email, "", roleSpecificId, department);
        }
        else if (role == "Security Officer")
        {
            user = new SecurityOfficer(userId, name, email, "", roleSpecificId);
        }
        else if (role == "Administrator")
        {
            user = new Administrator(userId, name, email, "", roleSpecificId);
        }

        if (user != NULL)
        {
            user->setPasswordHash(passwordHash);
            user->setActive(active);
            userService.addUser(user);
        }
    }

    return true;
}

void DataStorage::loadVehicles(UserService& userService, int& nextVehicleId)
{
    ifstream file(filePrefix + "vehicles.csv");
    if (!file.is_open())
    {
        nextVehicleId = 1;
        return;
    }

    string line = "";
    getline(file, line); // Skip header row
    int maxVehicleNum = 0;

    while (getline(file, line))
    {
        if (line.empty() || line == "\r")
        {
            continue;
        }

        vector<string> fields = parseCsvLine(line);
        if (fields.size() < 5 || fields[0].empty())
        {
            continue;
        }

        User* owner = userService.findById(fields[1]);
        CampusMember* member = dynamic_cast<CampusMember*>(owner);
        if (member != NULL)
        {
            member->addVehicle(Vehicle(fields[0], fields[2], fields[3], fields[4]));
        }

        int num = extractIdNumber(fields[0]);
        if (num > maxVehicleNum)
        {
            maxVehicleNum = num;
        }
    }

    nextVehicleId = maxVehicleNum + 1;
}

void DataStorage::loadPermits(PermitService& permitService)
{
    ifstream file(filePrefix + "permits.csv");
    if (!file.is_open())
    {
        ParkingPermit::setNextId(1);
        return;
    }

    string line = "";
    getline(file, line); // Skip header row
    int maxPermitNum = 0;

    while (getline(file, line))
    {
        if (line.empty() || line == "\r")
        {
            continue;
        }

        vector<string> fields = parseCsvLine(line);
        if (fields.size() < 7 || fields[0].empty())
        {
            continue;
        }

        ParkingPermit permit(fields[0], fields[1], fields[2], fields[3]);
        permit.restoreState(stringToPermitStatus(fields[4]), fields[5], fields[6]);
        permitService.addPermit(permit);

        int num = extractIdNumber(fields[0]);
        if (num > maxPermitNum)
        {
            maxPermitNum = num;
        }
    }

    ParkingPermit::setNextId(maxPermitNum + 1);
}

void DataStorage::loadVisitorPasses(PermitService& permitService)
{
    ifstream file(filePrefix + "visitor_passes.csv");
    if (!file.is_open())
    {
        permitService.setNextPassId(1);
        return;
    }

    string line = "";
    getline(file, line); // Skip header row
    int maxPassNum = 0;

    while (getline(file, line))
    {
        if (line.empty() || line == "\r")
        {
            continue;
        }

        vector<string> fields = parseCsvLine(line);
        if (fields.size() < 5 || fields[0].empty())
        {
            continue;
        }

        VisitorPass pass(fields[0], fields[1], fields[2], fields[3]);
        pass.setStatus(stringToPassStatus(fields[4]));
        if (fields.size() >= 6)
        {
            pass.assignSpace(fields[5]);
        }
        permitService.addVisitorPass(pass);

        int num = extractIdNumber(fields[0]);
        if (num > maxPassNum)
        {
            maxPassNum = num;
        }
    }

    permitService.setNextPassId(maxPassNum + 1);
}

void DataStorage::loadSpaces(GateService& gateService)
{
    ifstream file(filePrefix + "spaces.csv");
    if (!file.is_open())
    {
        return; // Keep GateService default spaces
    }

    string line = "";
    getline(file, line); // Skip header row
    vector<ParkingSpace> loadedSpaces;

    while (getline(file, line))
    {
        if (line.empty() || line == "\r")
        {
            continue;
        }

        vector<string> fields = parseCsvLine(line);
        if (fields.size() < 4 || fields[0].empty())
        {
            continue;
        }

        ParkingSpace space(fields[0], fields[1], fields[2],
                           stringToSpaceStatus(fields[3]));
        loadedSpaces.push_back(space);
    }

    if (!loadedSpaces.empty())
    {
        gateService.replaceSpaces(loadedSpaces);
    }
}

void DataStorage::loadViolations(EnforcementService& enforcementService)
{
    ifstream file(filePrefix + "violations.csv");
    if (!file.is_open())
    {
        Violation::setNextId(1);
        return;
    }

    string line = "";
    getline(file, line); // Skip header row
    int maxViolationNum = 0;

    while (getline(file, line))
    {
        if (line.empty() || line == "\r")
        {
            continue;
        }

        vector<string> fields = parseCsvLine(line);
        if (fields.size() < 5 || fields[0].empty())
        {
            continue;
        }

        Violation violation(fields[0], fields[1], fields[2], fields[3]);
        if (stringToViolationStatus(fields[4]) == VIOLATION_RESOLVED)
        {
            violation.resolve();
        }
        enforcementService.addViolation(violation);

        int num = extractIdNumber(fields[0]);
        if (num > maxViolationNum)
        {
            maxViolationNum = num;
        }
    }

    Violation::setNextId(maxViolationNum + 1);
}

void DataStorage::loadFines(EnforcementService& enforcementService)
{
    ifstream file(filePrefix + "fines.csv");
    if (!file.is_open())
    {
        Fine::setNextId(1);
        return;
    }

    string line = "";
    getline(file, line); // Skip header row
    int maxFineNum = 0;

    while (getline(file, line))
    {
        if (line.empty() || line == "\r")
        {
            continue;
        }

        vector<string> fields = parseCsvLine(line);
        if (fields.size() < 7 || fields[0].empty())
        {
            continue;
        }

        double amount = 0.0;
        try
        {
            amount = stod(fields[1]);
        }
        catch (...)
        {
            continue;
        }

        Fine fine(fields[0], amount, fields[2], fields[4], fields[5]);
        fine.restoreState(stringToFineStatus(fields[3]), fields[6]);
        enforcementService.addFine(fine);

        int num = extractIdNumber(fields[0]);
        if (num > maxFineNum)
        {
            maxFineNum = num;
        }
    }

    Fine::setNextId(maxFineNum + 1);
}

void DataStorage::loadPayments(EnforcementService& enforcementService)
{
    ifstream file(filePrefix + "payments.csv");
    if (!file.is_open())
    {
        enforcementService.setNextPaymentId(1);
        return;
    }

    string line = "";
    getline(file, line); // Skip header row
    int maxPaymentNum = 0;

    while (getline(file, line))
    {
        if (line.empty() || line == "\r")
        {
            continue;
        }

        vector<string> fields = parseCsvLine(line);
        if (fields.size() < 6 || fields[0].empty())
        {
            continue;
        }

        double amount = 0.0;
        try
        {
            amount = stod(fields[1]);
        }
        catch (...)
        {
            continue;
        }

        Payment payment(fields[0], amount, fields[2], fields[3], fields[5]);
        if (stringToPaymentStatus(fields[4]) == PAYMENT_REFUNDED)
        {
            payment.refund();
        }
        enforcementService.addPayment(payment);

        int num = extractIdNumber(fields[0]);
        if (num > maxPaymentNum)
        {
            maxPaymentNum = num;
        }
    }

    enforcementService.setNextPaymentId(maxPaymentNum + 1);
}

bool DataStorage::loadAll(UserService& userService,
                          PermitService& permitService,
                          GateService& gateService,
                          EnforcementService& enforcementService,
                          int& nextVehicleId)
{
    nextVehicleId = 1;
    userService.clear();
    permitService.clearAll();
    enforcementService.clearAll();

    if (!loadUsers(userService) || userService.getAllUsers().empty())
    {
        ParkingPermit::setNextId(1);
        Violation::setNextId(1);
        Fine::setNextId(1);
        permitService.setNextPassId(1);
        enforcementService.setNextPaymentId(1);
        return false;
    }

    loadVehicles(userService, nextVehicleId);
    loadPermits(permitService);
    loadVisitorPasses(permitService);
    loadSpaces(gateService);
    loadViolations(enforcementService);
    loadFines(enforcementService);
    loadPayments(enforcementService);

    return true;
}

bool DataStorage::saveAll(const UserService& userService,
                          const PermitService& permitService,
                          const GateService& gateService,
                          const EnforcementService& enforcementService) const
{
    bool ok = true;
    // Do not short-circuit so remaining files still save if one fails
    if (!saveUsers(userService)) ok = false;
    if (!saveVehicles(userService)) ok = false;
    if (!savePermits(permitService)) ok = false;
    if (!saveVisitorPasses(permitService)) ok = false;
    if (!saveSpaces(gateService)) ok = false;
    if (!saveViolations(enforcementService)) ok = false;
    if (!saveFines(enforcementService)) ok = false;
    if (!savePayments(enforcementService)) ok = false;
    return ok;
}

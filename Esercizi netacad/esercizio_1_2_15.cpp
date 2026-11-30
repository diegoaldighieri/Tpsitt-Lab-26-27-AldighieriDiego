#include <iostream>
#include <sstream>
#include <string>

const int MAX_MEMBERS = 10;

class Member {
public:
    Member() : id(0), name(""), months(0) {}
    Member(int id, const std::string& name) : id(id), name(name), months(0) {}

    int getId() const { return id; }

    bool extend(int n)
    {
        if (n <= 0) return false;
        months += n;
        return true;
    }

    void cancel() { months = 0; }

    void print() const
    {
        std::cout << "Member " << id << " : " << name
                  << ", subscription valid for " << months << " months" << std::endl;
    }

private:
    int id;
    std::string name;
    int months;
};

int findMember(Member members[], int id)
{
    if (id <= 0) return -1;
    for (int i = 0; i < MAX_MEMBERS; i++)
        if (members[i].getId() == id) return i;
    return -1;
}

int findFreeSlot(Member members[])
{
    for (int i = 0; i < MAX_MEMBERS; i++)
        if (members[i].getId() == 0) return i;
    return -1;
}

void printAll(Member members[])
{
    bool any = false;
    for (int i = 0; i < MAX_MEMBERS; i++)
    {
        if (members[i].getId() != 0)
        {
            members[i].print();
            any = true;
        }
    }
    if (!any) std::cout << "No members in the system" << std::endl;
    std::cout << std::endl;
}

int main()
{
    Member members[MAX_MEMBERS];
    std::string line;

    while (true)
    {
        printAll(members);
        if (!std::getline(std::cin, line)) break;
        if (!line.empty() && line.back() == '\r') line.pop_back();

        std::istringstream iss(line);
        std::string action;
        int id = 0;
        int n = 0;
        iss >> action;

        if (action == "quit") break;

        bool ok = false;
        if (action == "create")
        {
            std::string name;
            if (iss >> id && id > 0 && std::getline(iss >> std::ws, name)
                && findMember(members, id) == -1)
            {
                int slot = findFreeSlot(members);
                if (slot != -1)
                {
                    members[slot] = Member(id, name);
                    ok = true;
                }
            }
        }
        else if (action == "delete" && iss >> id)
        {
            int i = findMember(members, id);
            if (i != -1)
            {
                members[i] = Member();
                ok = true;
            }
        }
        else if (action == "extend" && iss >> id >> n)
        {
            int i = findMember(members, id);
            if (i != -1) ok = members[i].extend(n);
        }
        else if (action == "cancel" && iss >> id)
        {
            int i = findMember(members, id);
            if (i != -1)
            {
                members[i].cancel();
                ok = true;
            }
        }

        if (!ok) std::cout << "Cannot perform this operation" << std::endl;
    }

    return 0;
}

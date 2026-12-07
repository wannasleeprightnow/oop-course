#include "subj.h"

#include <iostream>
#include <memory>
#include <sstream>

const std::vector<std::string> TypeName = {
    "(unknown)", "Internet", "Local network", "Local resource", "Email"};

namespace {
bool ReadInt(const char* prompt, int& value) {
  std::string line;
  while (true) {
    std::cout << prompt;
    if (!std::getline(std::cin, line)) {
      return false;
    }
    std::istringstream input(line);
    if (input >> value) {
      input >> std::ws;
      if (input.eof()) {
        return true;
      }
    }
    std::cout << "Input an integer.\n";
  }
}

bool SelectType(ItemType& type) {
  while (true) {
    std::cout << "Select address type:\n";
    for (int index = 1; index <= 4; ++index) {
      std::cout << index << ". " << TypeName[index] << '\n';
    }
    int value;
    if (!ReadInt("Input type: ", value)) {
      return false;
    }
    if (value >= 1 && value <= 4) {
      type = static_cast<ItemType>(value);
      return true;
    }
    std::cout << "Invalid type.\n";
  }
}

std::unique_ptr<Base> CreateFromMenu() {
  ItemType type;
  if (!SelectType(type)) {
    return nullptr;
  }
  std::unique_ptr<Base> address(Base::Create(type));
  address->Input();
  if (!std::cin) {
    return nullptr;
  }
  return address;
}

static bool ReadLine(const char* prompt, std::string& value) {
  std::cout << prompt;
  return static_cast<bool>(std::getline(std::cin, value));
}
}  // namespace

class InternetAddress : public Base {
 private:
  std::string protocol;
  std::string node_name;
  std::string path;
  std::string filename;

 public:
  InternetAddress() : Base(IT_INTERNET) {}
  bool Input();
  void Print() const;
  const std::string& GetNodeName() const { return node_name; }
};

class LocalNetworkAddress : public Base {
 private:
  std::string machine_name;
  std::string path;
  std::string filename;

 public:
  LocalNetworkAddress() : Base(IT_LOCAL_NETWORK) {}
  bool Input();
  void Print() const;
  const std::string& GetNodeName() const { return machine_name; }
};

class LocalResourceAddress : public Base {
 private:
  char disk_letter;
  std::string path;
  std::string filename;

 public:
  LocalResourceAddress() : Base(IT_LOCAL_RESOURCE), disk_letter('C') {}
  bool Input();
  void Print() const;
};

class EmailAddress : public Base {
 private:
  std::string node_name;
  std::string username;

 public:
  EmailAddress() : Base(IT_EMAIL) {}
  bool Input();
  void Print() const;
  const std::string& GetNodeName() const { return node_name; }
};

bool InternetAddress::Input() {
  return ReadLine("Input protocol: ", protocol) &&
         ReadLine("Input node name: ", node_name) &&
         ReadLine("Input path: ", path) &&
         ReadLine("Input filename: ", filename) && InputDescription();
}

bool LocalNetworkAddress::Input() {
  return ReadLine("Input machine name: ", machine_name) &&
         ReadLine("Input path: ", path) &&
         ReadLine("Input filename: ", filename) && InputDescription();
}

bool LocalResourceAddress::Input() {
  std::string disk;
  while (true) {
    if (!ReadLine("Input disk letter (A-Z): ", disk)) {
      return false;
    }
    if (disk.size() == 1 && ((disk[0] >= 'A' && disk[0] <= 'Z') ||
                             (disk[0] >= 'a' && disk[0] <= 'z'))) {
      disk_letter = disk[0];
      break;
    }
    std::cout << "Invalid disk letter. Try again.\n";
  }
  return ReadLine("Input path: ", path) &&
         ReadLine("Input filename: ", filename) && InputDescription();
}

bool EmailAddress::Input() {
  return ReadLine("Input node name: ", node_name) &&
         ReadLine("Input username: ", username) && InputDescription();
}

void InternetAddress::Print() const {
  std::cout << "\tProtocol: " << protocol << "\n\tNode name: " << node_name
            << "\n\tDescription: " << GetDescription()
            << "\n\tAddress: " << protocol << "://" << node_name << '/';
  if (!path.empty()) {
    std::cout << path << '/';
  }
  std::cout << filename << "\n\n";
}

void LocalNetworkAddress::Print() const {
  std::cout << "\tMachine name: " << machine_name
            << "\n\tDescription: " << GetDescription() << "\n\tAddress: \\\\"
            << machine_name << '\\';
  if (!path.empty()) {
    std::cout << path << '\\';
  }
  std::cout << filename << "\n\n";
}

void LocalResourceAddress::Print() const {
  std::cout << "\tDisk: " << disk_letter
            << ":\n\tDescription: " << GetDescription()
            << "\n\tAddress: " << disk_letter << ":\\";
  if (!path.empty()) {
    std::cout << path << '\\';
  }
  std::cout << filename << "\n\n";
}

void EmailAddress::Print() const {
  std::cout << "\tDescription: " << GetDescription()
            << "\n\tAddress: " << username << '@' << node_name << "\n\n";
}

Base::Base(ItemType item_type) : type(item_type) {}

bool Base::InputDescription() {
  return ReadLine("Input description: ", description);
}

ItemType Base::GetType() const { return type; }

const std::string& Base::GetDescription() const { return description; }

Base* Base::Create(ItemType type) {
  switch (type) {
    case IT_INTERNET:
      return new InternetAddress();
    case IT_LOCAL_NETWORK:
      return new LocalNetworkAddress();
    case IT_LOCAL_RESOURCE:
      return new LocalResourceAddress();
    case IT_EMAIL:
      return new EmailAddress();
    default:
      return nullptr;
  }
}

void Base::Input() {
  switch (type) {
    case IT_INTERNET:
      static_cast<InternetAddress*>(this)->Input();
      break;
    case IT_LOCAL_NETWORK:
      static_cast<LocalNetworkAddress*>(this)->Input();
      break;
    case IT_LOCAL_RESOURCE:
      static_cast<LocalResourceAddress*>(this)->Input();
      break;
    case IT_EMAIL:
      static_cast<EmailAddress*>(this)->Input();
      break;
    default:
      break;
  }
}

void Base::Print() const {
  std::cout << TypeName[type] << ":\n";
  switch (type) {
    case IT_INTERNET:
      static_cast<const InternetAddress*>(this)->Print();
      break;
    case IT_LOCAL_NETWORK:
      static_cast<const LocalNetworkAddress*>(this)->Print();
      break;
    case IT_LOCAL_RESOURCE:
      static_cast<const LocalResourceAddress*>(this)->Print();
      break;
    case IT_EMAIL:
      static_cast<const EmailAddress*>(this)->Print();
      break;
  }
}

std::string Base::GetNodeName() const {
  switch (type) {
    case IT_INTERNET:
      return static_cast<const InternetAddress*>(this)->GetNodeName();
    case IT_LOCAL_NETWORK:
      return static_cast<const LocalNetworkAddress*>(this)->GetNodeName();
    case IT_LOCAL_RESOURCE:
      return std::string();
    case IT_EMAIL:
      return static_cast<const EmailAddress*>(this)->GetNodeName();
  }
  return std::string();
}

Base* SubjList::GetItem(int index) const {
  return dynamic_cast<Base*>(List::GetItem(index));
}

Base* SubjList::Remove(int index) {
  return dynamic_cast<Base*>(List::Remove(index));
}

void SubjList::Print() const {
  if (Head() == nullptr) {
    std::cout << "List is empty.\n";
    return;
  }
  int index = 0;
  for (Item* item = Head(); item != nullptr; item = item->Next()) {
    std::cout << index++ << ". ";
    static_cast<const Base*>(item)->Print();
  }
}

void SubjList::PrintType(ItemType type) const {
  bool found = false;
  for (Item* item = Head(); item != nullptr; item = item->Next()) {
    const Base* address = static_cast<const Base*>(item);
    if (address->GetType() == type) {
      address->Print();
      found = true;
    }
  }
  if (!found) {
    std::cout << "No addresses of this type.\n";
  }
}

void SubjList::Find(const std::string& keyword) const {
  bool found = false;
  for (Item* item = Head(); item != nullptr; item = item->Next()) {
    const Base* address = static_cast<const Base*>(item);
    if (address->GetDescription().find(keyword) != std::string::npos) {
      address->Print();
      found = true;
    }
  }
  if (!found) {
    std::cout << "No addresses found.\n";
  }
}

void SubjList::Sort() {
  const int count = Count();
  for (int remaining = count - 1; remaining > 0; --remaining) {
    bool swapped = false;
    Base* current = static_cast<Base*>(Head());
    for (int index = 0; index < remaining; ++index) {
      Base* next = static_cast<Base*>(current->Next());
      if (current->GetNodeName() > next->GetNodeName()) {
        Insert(index, Remove(index + 1));
        swapped = true;
      } else {
        current = next;
      }
    }
    if (!swapped) {
      break;
    }
  }
}

void Menu(SubjList& list) {
  while (true) {
    std::cout << "\n========== MENU ==========\n"
                 "1. Add address\n"
                 "2. Insert address\n"
                 "3. Delete address at index\n"
                 "4. Remove address at index\n"
                 "5. Find by keyword in description\n"
                 "6. Sort by node name\n"
                 "7. Print all addresses\n"
                 "8. Print addresses of a type\n"
                 "9. Count\n"
                 "10. Get address at index\n"
                 "11. Get index by pointer\n"
                 "12. Edit address at index\n"
                 "13. Clear list\n"
                 "0. Exit\n"
                 "==========================\n";
    int choice;
    if (!ReadInt("Input choice: ", choice) || choice == 0) {
      return;
    }

    int index = 0;
    if (choice == 2 || choice == 3 || choice == 4 || choice == 10 ||
        choice == 12) {
      if (!ReadInt("Input index: ", index)) {
        return;
      }
    }

    switch (choice) {
      case 1:
      case 2: {
        std::unique_ptr<Base> address = CreateFromMenu();
        if (!address) {
          if (!std::cin) {
            return;
          }
          std::cout << "Address input failed.\n";
          break;
        }
        if (choice == 1) {
          list.Add(address.release());
          std::cout << "Address added.\n";
        } else {
          list.Insert(index, address.release());
          std::cout << "Address inserted.\n";
        }
        break;
      }
      case 3:
        if (list.GetItem(index) == nullptr) {
          std::cout << "Address not found.\n";
        } else {
          list.Delete(index);
          std::cout << "Address deleted.\n";
        }
        break;
      case 4: {
        std::unique_ptr<Base> address(list.Remove(index));
        if (!address) {
          std::cout << "Address not found.\n";
        } else {
          address->Print();
          std::cout << "Address removed.\n";
        }
        break;
      }
      case 5: {
        std::string keyword;
        std::cout << "Input keyword: ";
        if (!std::getline(std::cin, keyword)) {
          return;
        }
        list.Find(keyword);
        break;
      }
      case 6:
        list.Sort();
        std::cout << "List sorted by node name.\n";
        break;
      case 7:
        list.Print();
        break;
      case 8: {
        ItemType type;
        if (!SelectType(type)) {
          return;
        }
        list.PrintType(type);
        break;
      }
      case 9:
        std::cout << "Number of addresses: " << list.Count() << '\n';
        break;
      case 10: {
        Base* address = list.GetItem(index);
        if (address == nullptr) {
          std::cout << "Address not found.\n";
        } else {
          std::cout << "Item pointer: " << static_cast<Item*>(address) << '\n';
          address->Print();
        }
        break;
      }
      case 11: {
        std::string line;
        std::cout << "Input pointer (0x...): ";
        if (!std::getline(std::cin, line)) {
          return;
        }
        std::istringstream input(line);
        void* pointer = nullptr;
        if (!(input >> pointer) || !(input >> std::ws).eof()) {
          std::cout << "Invalid pointer.\n";
          break;
        }
        std::cout << "Index: " << list.GetIndex(static_cast<Item*>(pointer))
                  << '\n';
        break;
      }
      case 12: {
        Base* address = list.GetItem(index);
        if (address == nullptr) {
          std::cout << "Address not found.\n";
          break;
        }
        std::unique_ptr<Base> replacement(Base::Create(address->GetType()));
        replacement->Input();
        if (!std::cin) {
          return;
        }
        list.Delete(index);
        list.Insert(index, replacement.release());
        std::cout << "Address updated.\n";
        break;
      }
      case 13:
        list.Clear();
        std::cout << "List cleared.\n";
        break;
      default:
        std::cout << "Invalid choice.\n";
        break;
    }
  }
}

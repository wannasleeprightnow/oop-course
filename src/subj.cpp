#include "subj.h"

#include <iostream>

const char* const TypeName[] = {"(unknown)", "Internet", "Local network",
                                "Local resource", "Email"};

static bool ReadLine(const char* prompt, std::string& value) {
  std::cout << prompt;
  return static_cast<bool>(std::getline(std::cin, value));
}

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
  const std::string& GetNodeName() const {
    static const std::string empty;
    return empty;
  }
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

bool Base::Input() {
  switch (type) {
    case IT_INTERNET:
      return static_cast<InternetAddress*>(this)->Input();
    case IT_LOCAL_NETWORK:
      return static_cast<LocalNetworkAddress*>(this)->Input();
    case IT_LOCAL_RESOURCE:
      return static_cast<LocalResourceAddress*>(this)->Input();
    case IT_EMAIL:
      return static_cast<EmailAddress*>(this)->Input();
    default:
      return false;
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

const std::string& Base::GetNodeName() const {
  switch (type) {
    case IT_INTERNET:
      return static_cast<const InternetAddress*>(this)->GetNodeName();
    case IT_LOCAL_NETWORK:
      return static_cast<const LocalNetworkAddress*>(this)->GetNodeName();
    case IT_LOCAL_RESOURCE:
      return static_cast<const LocalResourceAddress*>(this)->GetNodeName();
    case IT_EMAIL:
      return static_cast<const EmailAddress*>(this)->GetNodeName();
  }
  static const std::string empty;
  return empty;
}

void SubjList::Add(Base* item) { List::Add(item); }

void SubjList::Insert(int index, Base* item) { List::Insert(index, item); }

Base* SubjList::GetItem(int index) const {
  return static_cast<Base*>(List::GetItem(index));
}

Base* SubjList::Remove(int index) {
  return static_cast<Base*>(List::Remove(index));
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

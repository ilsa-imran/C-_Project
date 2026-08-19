#include<iostream>
#include<string>
#include<vector>
#include<queue>
#include<chrono>
#include<math.h>
using namespace std;
//CONSTANTS & GLOBALS
int const max_areas = 50;
bool emergencyMode = false;
//STRUCTS
struct Area {
	string name;
	double population;
	double availableFood;
	double foodNeed;
	float heatIndex;
	int risk;
};
struct Donor {
	string name;
	string type;      // Restaurant, NGO, Household
	string location;
	double foodQty = 0;
	Donor* next;
};
struct BSTNode {
	string name;
	BSTNode* left;
	BSTNode* right;
};
struct DeliveryRecord {
	string DonorName;
	string AreaName;
	int Quantity;
	double Time;
};
struct Node {
	DeliveryRecord Data;
	Node* Next;
};
//GLOBAL DATA STRUCTURES
Area heap[max_areas];
int heapSize = 0;

Donor* head = NULL;  // linked list head
int donorCount = 0;  // total active donors
BSTNode* bstRoot = NULL;

Node* Head = NULL;  // delivery records linked list
//GRAPH - AREA & RESTAURANT DATA
vector<int>adj_PovertyArea[7];
vector<int>adj_Orangi[7];
vector<int>adj_Lyari[7];
vector<int>adj_Korangi[7];
vector<int>adj_Machar[7];
vector<int>adj_Sohrab[7];

//first one is empty to avoid confusion as vector starts from 1-6 similarly i will start array from 1-6
//second one is warehouse in array and rest are high poverty area
string PovertyAreas[7] = { "","Warehouse","Orangi_Town","Lyari","Korangi","Machar_Colony","Sohrab_Goth" };

//first one is empty to avoid confusion as vector starts from 1-6 similarly i will start array from 1-6
//second one in each array is area name where all the next 5 are restaurants of that area
string OrangiRestaurants[7] = { " ","Orangi_Town","Gohar_Restaurant","Yumz_Restaurant","Milmasthon_Restaurnat","Gul_Shinwari_Restaurant","Baba_Fareed_Restaurant_&_Persain_Darbar" };
string LyariRestaurants[7] = { "","Lyari","Mama_Fast_Food","Spicy_Corner","Jama_Restaurant","Tandoor_ki_Roti_Mr._Mk","Chhipa_BarbQ_Restaurant" };
string KorangiRestaurants[7] = { "","Korangi","Noman_Restaurant_Fast_Food_&_BBQ","Mustafa_Darbar_Restaurant","Shandaar_Shinwari_BBQ_restaurant","Boss_Cafe","BB_Restaurant_&_Cafe" };
string MacharRestaurants[7] = { "","Machar_Colony","Shinwari_Green_Restaurant","A.K_Mansalwa_Restaurant","Lala_Hotel","Afzal_Hotel","Cafe_Al_Hassan_Restaurant" };
string SohrabRestaurants[7] = { "","Sohrab_Goth","Al_Harmain_Restaurant","Geo_Erdogan_Restaurant","Baba_Nazar_khil_Restaurnat","Fayyaz_pakwan_&_Biryani_Center","New_quetta_Hotel" };

//AREA DATA 
Area allAreas[max_areas];
int n = 0;
// clock for AssignFood timing
clock_t c_start, c_end;

//BST FUNCTIONS (Donor Search)
BSTNode* insertBST(BSTNode* root, string name) {
	if (root == NULL) {
		BSTNode* newNode = new BSTNode;
		newNode->name = name;
		newNode->left = NULL;
		newNode->right = NULL;
		return newNode;
	}
	if (name < root->name) {
		root->left = insertBST(root->left, name);
	}
	else if (name > root->name) {
		root->right = insertBST(root->right, name);
	}
	return root;
}

bool searchBST(BSTNode* root, string name) {
	if (root == NULL) {
		return false;
	}
	if (root->name == name) {
		return true;
	}
	else if (name < root->name) {
		return searchBST(root->left, name);
	}
	else {
		return searchBST(root->right, name);
	}
}

BSTNode* findMin(BSTNode* root) {
	while (root->left != NULL) {
		root = root->left;
	}
	return root;
}

BSTNode* deleteBST(BSTNode* root, string name) {
	if (root == NULL) {
		return NULL;
	}
	if (name < root->name) {
		root->left = deleteBST(root->left, name);
	}
	else if (name > root->name) {
		root->right = deleteBST(root->right, name);
	}
	else {
		if (root->left == NULL && root->right == NULL) {
			delete root;
			return NULL;
		}
		else if (root->left == NULL) {
			BSTNode* temp = root->right;
			delete root;
			return temp;
		}
		else if (root->right == NULL) {
			BSTNode* temp = root->left;
			delete root;
			return temp;
		}
		else {
			BSTNode* temp = findMin(root->right);
			root->name = temp->name;
			root->right = deleteBST(root->right, temp->name);
		}
	}
	return root;
}

//DONOR MANAGEMENT (Linked List + BST)
void addDonor(string name, string type, string location, double foodQty) {
	if (searchBST(bstRoot, name)) { //check krega agar donor h already
		cout << "Donor already exists!" << endl;
		return;
	}
	Donor* newDonor = new Donor; //linked list ki insertion (at begin)
	newDonor->name = name;
	newDonor->type = type;
	newDonor->location = location;
	newDonor->foodQty = foodQty;
	newDonor->next = head;
	head = newDonor;
	donorCount++;
	bstRoot = insertBST(bstRoot, name); //tree m insertion
	cout << "Donor '" << name << "' added successfully!" << endl;
}

Donor* searchDonor(string name) {
	Donor* temp = head;
	while (temp != NULL) {
		if (temp->name == name) {
			return temp;
		}
		temp = temp->next;
	}
	return NULL;
}

void deleteDonor(string name) {
	if (head == NULL) {
		cout << "No donors in the list!" << endl;
		return;
	}
	if (!searchBST(bstRoot, name)) { //search through bst
		cout << "Donor '" << name << "' not found!" << endl;
		return;
	}
	if (head->name == name) {
		Donor* temp = head;
		head = head->next;
		delete temp;
		donorCount--;
		bstRoot = deleteBST(bstRoot, name);
		cout << "Donor '" << name << "' removed successfully." << endl;
		return;
	}
	Donor* prev = head;
	Donor* curr = head->next;
	while (curr != NULL) {
		if (curr->name == name) {
			prev->next = curr->next;
			delete curr;
			donorCount--;
			bstRoot = deleteBST(bstRoot, name);
			cout << "Donor '" << name << "' removed successfully." << endl;
			return;
		}
		prev = curr;
		curr = curr->next;
	}
}

void displayDonors() {
	if (head == NULL) {
		cout << "No donors available!" << endl;
		return;
	}
	cout << endl;
	cout << "--- Current active Donors ---" << endl;
	Donor* temp = head;
	int i = 1;
	while (temp != NULL) {
		cout << i << ". " << temp->name << endl;
		cout << "   Type    : " << temp->type << endl;
		cout << "   Location: " << temp->location << endl;
		cout << "   Food Qty: " << temp->foodQty << " kgs" << endl;
		cout << endl;
		temp = temp->next;
		i++;
	}
	cout << "Total Active Donors: " << donorCount << endl;
}

void sortDonorsByQty() {
	if (head == NULL || head->next == NULL) {
		return;  // nothing to sort
	}
	// insertion sort on linked list by foodQty descending
	Donor* sorted = NULL;
	Donor* curr = head;
	while (curr != NULL) {
		Donor* next = curr->next;
		if (sorted == NULL || curr->foodQty > sorted->foodQty) {
			curr->next = sorted;
			sorted = curr;
		}
		else {
			Donor* temp = sorted;
			while (temp->next != NULL && temp->next->foodQty >= curr->foodQty) {
				temp = temp->next;
			}
			curr->next = temp->next;
			temp->next = curr;
		}
		curr = next;
	}
	head = sorted;
	cout << "Donors sorted by food quantity!" << endl;
}

int getDonorCount() {
	return donorCount;
}

//AREA RISK & MAX HEAP
int calcAvgRisk(double need, double available, float heatIndex) {
	if (available == 0) {
		return 100; // if no food
	}
	double shortage = need - available;
	if (shortage <= 0) {
		return 0; // if available>need means no shortage
	}
	//food shortage contributes 70% in risk factor and heat contributs 30%
	int risk = (int)((shortage / need) * 70) + (int)(heatIndex * 30 / 100);
	return risk;
}

void maxHeapify(Area heap[], int i, int size) {
	int max = i;
	int l = 2 * i;       // left child
	int r = 2 * i + 1;   // right child
	if (l <= size && heap[l].risk > heap[max].risk) {
		max = l;
	}
	if (r <= size && heap[r].risk > heap[max].risk) {
		max = r;
	}
	if (max != i) {
		swap(heap[i], heap[max]);
		maxHeapify(heap, max, size);
	}
}

void buildMaxHeap(Area allAreas[], int n) {
	// copy allAreas into heap first
	for (int i = 0; i < n; i++) {
		heap[i + 1] = allAreas[i];
	}
	heapSize = n;
	for (int i = heapSize / 2; i > 0; i--) {
		maxHeapify(heap, i, heapSize);
	}
}

void insertHeap(Area a) {
	if (heapSize >= max_areas) {
		cout << "Heap is full!" << endl;
		return;
	}
	heapSize++;
	heap[heapSize] = a;
	int i = heapSize;
	while (i > 1) {
		int parent = i / 2;
		if (heap[i].risk > heap[parent].risk) {
			swap(heap[i], heap[parent]);
			i = parent;
		}
		else {
			break;
		}
	}
}

void checkEmergency(Area allAreas[], int n) {
	float const emergency = 40.0;
	for (int i = 0; i < n; i++) {
		if (allAreas[i].heatIndex > emergency) {
			emergencyMode = true;
			cout << endl;
			cout << "!!! EMERGENCY MODE ACTIVATED !!!" << endl;
			cout << "Area          : " << allAreas[i].name << endl;
			cout << "Heat Index    : " << allAreas[i].heatIndex << endl;
			cout << "Risk Score    : " << allAreas[i].risk << endl;
			cout << "Food Needed   : " << allAreas[i].foodNeed << " kgs" << endl;
			cout << "Food Available: " << allAreas[i].availableFood << " kgs" << endl;
			allAreas[i].risk = 100; //increase risk so that come at top of heap
			buildMaxHeap(allAreas, n);
		}
	}
	if (!emergencyMode) {
		cout << "No emergency detected. All heat levels are normal." << endl;
	}
}

//AREA MANAGEMENT (Linked list and heap)
void addArea(Area allAreas[], int& n) {
	if (n >= max_areas) {
		cout << "Error: Couldn't add more areas!! Limit reached!!";
		return;
	}
	Area a;
	cout << "Enter area name: ";
	cin >> a.name;
	cout << "Enter the current population:";
	cin >> a.population;
	cout << "Enter food currently available there(in kgs):";
	cin >> a.availableFood;
	cout << "Enter food needed(in kgs):";
	cin >> a.foodNeed;
	cout << "Enter current heat index of the area: ";
	cin >> a.heatIndex;
	a.risk = calcAvgRisk(a.foodNeed, a.availableFood, a.heatIndex);
	allAreas[n] = a;
	n++;
	insertHeap(a);
	checkEmergency(allAreas, n); //check if added area is at emergency
}

void updateArea(Area allAreas[], int n) {
	string search;
	Area newA;
	bool found = false;
	cout << "Enter the name of area you want to update: ";
	cin >> search;
	for (int i = 0; i < n; i++) {
		if (allAreas[i].name == search) {
			cout << "Area found!! " << endl;
			found = true;
			cout << "Enter details to update:" << endl;
			cout << "Enter new name:";
			cin >> newA.name;
			cout << "Enter new population: ";
			cin >> newA.population;
			cout << "Enter new food available:";
			cin >> newA.availableFood;
			cout << "Enter new food requirement:";
			cin >> newA.foodNeed;
			cout << "Enter new heat index:";
			cin >> newA.heatIndex;
			newA.risk = calcAvgRisk(newA.foodNeed, newA.availableFood, newA.heatIndex);
			allAreas[i] = newA;
			buildMaxHeap(allAreas, n);
			checkEmergency(allAreas, n);
			cout << "Details updated successfully!!!" << endl;
			break;
		}
	}
	if (!found) {
		cout << "Error: Couldn't find the area that you searched!!" << endl;
	}
}

//function to sort by name before binary search
void sortByName(Area allAreas[], int n) {
	for (int i = 0; i < n - 1; i++) {
		for (int j = 0; j < n - i - 1; j++) {
			if (allAreas[j].name > allAreas[j + 1].name) {
				swap(allAreas[j], allAreas[j + 1]);
			}
		}
	}
}

void searchArea(Area allAreas[], int n) {
	if (n == 0) {
		cout << "No areas added yet!" << endl;
		return;
	}
	string search;
	cout << "Enter area name to search: ";
	cin >> search;
	Area temp[max_areas];
	for (int i = 0; i < n; i++) {
		temp[i] = allAreas[i];
	}
	sortByName(temp, n);
	//binary search
	int low = 0, high = n - 1, mid = 0;
	bool found = false;
	while (low <= high) {
		mid = (low + high) / 2;
		if (allAreas[mid].name == search) {
			found = true;
			break;
		}
		else if (allAreas[mid].name < search) {
			low = mid + 1;
		}
		else {
			high = mid - 1;
		}
	}
	if (found) {
		cout << endl;
		cout << "SUCCESS: Area found!!" << endl;
		cout << "Name        : " << allAreas[mid].name << endl;
		cout << "Population  : " << allAreas[mid].population << endl;
		cout << "Food Available: " << allAreas[mid].availableFood << " kgs" << endl;
		cout << "Food Needed : " << allAreas[mid].foodNeed << " kgs" << endl;
		cout << "Heat Index  : " << allAreas[mid].heatIndex << endl;
		cout << "Risk Score  : " << allAreas[mid].risk << endl;
	}
	else {
		cout << "Error: Area not found!!" << endl;
	}
}

Area serveNextArea(Area heap[], int& heapSize) {
	if (heapSize == 0) {
		cout << "No areas in queue!" << endl;
		Area empty = {};
		return empty;
	}
	cout << endl;
	cout << "--- Serving Next Critical Area ---" << endl;
	cout << "Name          : " << heap[1].name << endl;
	cout << "Population    : " << heap[1].population << endl;
	cout << "Food Needed   : " << heap[1].foodNeed << " kgs" << endl;
	cout << "Food Available: " << heap[1].availableFood << " kgs" << endl;
	cout << "Heat Index    : " << heap[1].heatIndex << endl;
	cout << "Risk Score    : " << heap[1].risk << endl;
	Area served = heap[1];     // save before removing
	heap[1] = heap[heapSize];
	heapSize--;
	maxHeapify(heap, 1, heapSize);
	return served;
}

void displayAreas(Area allAreas[], int n) {
	if (n == 0) {
		cout << "No areas added yet!" << endl;
		return;
	}
	cout << endl;
	cout << "--- All Areas ---" << endl;
	for (int i = 0; i < n; i++) {
		double shortage = allAreas[i].foodNeed - allAreas[i].availableFood;
		if (shortage < 0) {
			shortage = 0;
		}
		cout << i + 1 << ". " << allAreas[i].name << endl;
		cout << "   Population    : " << allAreas[i].population << endl;
		cout << "   Food Available: " << allAreas[i].availableFood << " kgs" << endl;
		cout << "   Food Needed   : " << allAreas[i].foodNeed << " kgs" << endl;
		cout << "   Shortage      : " << shortage << " kgs" << endl;
		cout << "   Heat Index    : " << allAreas[i].heatIndex << endl;
		cout << "   Risk Score    : " << allAreas[i].risk << endl;
	}
}

void sortByShortage(Area allAreas[], int n) {
	if (n == 0) {
		cout << "No areas added yet!" << endl;
		return;
	}
	//changes in temp array
	Area temp[max_areas];
	for (int i = 0; i < n; i++) {
		temp[i] = allAreas[i];
	}
	//bubble sort
	for (int i = 0; i < n - 1; i++) {
		for (int j = 0; j < n - i - 1; j++) {
			double shortage1 = temp[j].foodNeed - temp[j].availableFood; //calculating shortage
			double shortage2 = temp[j + 1].foodNeed - temp[j + 1].availableFood;
			if (shortage1 < shortage2) {
				swap(temp[j], temp[j + 1]);
			}
		}
	}
	cout << endl;
	cout << "--- Areas Sorted by Shortage (Highest First) ---" << endl;
	displayAreas(temp, n);
}

void sortBySupply(Area allAreas[], int n) {
	if (n == 0) {
		cout << "No areas added yet!" << endl;
		return;
	}
	//sort the temp array not original
	Area temp[max_areas];
	for (int i = 0; i < n; i++) {
		temp[i] = allAreas[i];
	}
	// selection sort by food availability(less food means less supply)
	for (int i = 0; i < n - 1; i++) {
		int min = i;
		for (int j = i + 1; j < n; j++) {
			if (temp[j].availableFood < temp[min].availableFood) {
				min = j;
			}
		}
		if (min != i) {
			swap(temp[i], temp[min]);
		}
	}
	cout << endl;
	cout << "--- Areas Sorted by Supply (Lowest First) ---" << endl;
	displayAreas(temp, n);
}

void displayHighRisk(Area allAreas[], int n) {
	if (n == 0) {
		cout << "No areas added yet!" << endl;
		return;
	}
	int const riskFinal = 50;  //ABOVE 50 MEANS RISK
	bool found = false;
	cout << endl;
	cout << "--- High Risk Areas ---" << endl;
	for (int i = 0; i < n; i++) {
		if (allAreas[i].risk > riskFinal) {
			found = true;
			double shortage = allAreas[i].foodNeed - allAreas[i].availableFood;
			if (shortage < 0) {
				shortage = 0;
			}
			cout << "Name          : " << allAreas[i].name << endl;
			cout << "Population    : " << allAreas[i].population << endl;
			cout << "Food Available: " << allAreas[i].availableFood << " kgs" << endl;
			cout << "Food Needed   : " << allAreas[i].foodNeed << " kgs" << endl;
			cout << "Shortage      : " << shortage << " kgs" << endl;
			cout << "Heat Index    : " << allAreas[i].heatIndex << endl;
			cout << "Risk Score    : " << allAreas[i].risk << endl;
		}
	}
	if (!found) {
		cout << "No high risk areas found. All areas are stable." << endl;
	}
}

//GRAPH FUNCTIONS (BFS)
void AddEdge_Area(int Loc_Id1, int Loc_Id2, string AreaName) {//loc_ID1 represenst 1 vertex and loc_id2 2 vertex which is connected by loc_id1.
	if (AreaName == "Poverty_Area") {
		adj_PovertyArea[Loc_Id1].push_back(Loc_Id2);
		adj_PovertyArea[Loc_Id2].push_back(Loc_Id1);
	}
	else if (AreaName == "Orangi_Town") {
		adj_Orangi[Loc_Id1].push_back(Loc_Id2);
		adj_Orangi[Loc_Id2].push_back(Loc_Id1);
	}
	else if (AreaName == "Lyari") {
		adj_Lyari[Loc_Id1].push_back(Loc_Id2);
		adj_Lyari[Loc_Id2].push_back(Loc_Id1);
	}
	else if (AreaName == "Korangi") {
		adj_Korangi[Loc_Id1].push_back(Loc_Id2);
		adj_Korangi[Loc_Id2].push_back(Loc_Id1);
	}
	else if (AreaName == "Machar_Colony") {
		adj_Machar[Loc_Id1].push_back(Loc_Id2);
		adj_Machar[Loc_Id2].push_back(Loc_Id1);
	}
	else if (AreaName == "Sohrab_Goth") {
		adj_Sohrab[Loc_Id1].push_back(Loc_Id2);
		adj_Sohrab[Loc_Id2].push_back(Loc_Id1);
	}
}

string AssignName(string Array[], int index) {
	if (index >= 1 && index <= 6) {
		return Array[index];
	}
	return "Invalid";
}

void printGraph(vector<int>adj[], int vertex, string AreaName, string Array[]) {
	int i = 1;
	if (AreaName == "Poverty Area") {
		cout << "=====================Displaying Adjancy list of Poverty Area======================" << endl;
	}
	else if (AreaName == "Orangi_Town") {
		cout << "=====================Displaying Adjancy list of 'Orangi Town'======================" << endl;
	}
	else if (AreaName == "Lyari") {
		cout << "=====================Displaying Adjancy list of 'Lyari'======================" << endl;
	}
	else if (AreaName == "Korangi") {
		cout << "=====================Displaying Adjancy list of 'Korangi'======================" << endl;
	}
	else if (AreaName == "Machar_Colony") {
		cout << "=====================Displaying Adjancy list of 'Machar Colony'======================" << endl;
	}
	else if (AreaName == "Sohrab_Goth") {
		cout << "=====================Displaying Adjancy list of 'Sohrab Goth'======================" << endl;
	}
	for (int V = 1; V <= vertex; V++) {
		cout << "\nAdjancy list of vertex '" << Array[i] << "'" << endl;
		cout << "Head";
		for (auto i : adj[V]) {
			string name = AssignName(Array, i);
			cout << " -> " << name;
		}
		cout << " -> End" << endl;
		i++;//Area[i] can display name of area (vertex name)
	}
	cout << endl;
}

bool Visited_Table[7];
int Pred[7];

void bfsnearest_Donor(vector<int> adj[], string value, string Array[]) {//string value is source always
	//This function gives nearest donor of that area
	for (int i = 1; i <= 6; i++) {
		Visited_Table[i] = false;
		Pred[i] = -1;
	}
	queue<int>q;
	q.push(1);
	Visited_Table[1] = 1;
	cout << "Nearest Donor in " << value << ":" << endl;
	while (!q.empty()) {
		int node = q.front();
		string name = AssignName(Array, node);
		cout << " * " << name << endl;
		q.pop();
		vector<int>::iterator it;
		for (it = adj[node].begin(); it != adj[node].end(); it++) {
			if (!Visited_Table[*it]) {
				Visited_Table[*it] = true;
				Pred[*it] = node;
				q.push(*it);
			}
		}
	}
}

void displayArray() {
	for (int i = 1; i < 7; i++) {
		cout << "\n" << Pred[i] << endl;
	}
}

void selectOptimalDonor(string Array[], string Area, string RestaurantName) {
	int index = 0;
	vector<int>path;
	for (int i = 1; i < 7; i++) {
		if (RestaurantName == Array[i]) {
			index = i;
		}
	}
	while (index != -1) {//tracking path and storing in vector from Pred Array
		path.push_back(index);
		index = Pred[index];
	}
	cout << "\nShortest Path from '" << RestaurantName << "' to Poverty Area '" << Area << "':" << endl;
	cout << RestaurantName << " -> ";
	for (int i = 1; i < path.size(); i++) {
		string name = AssignName(Array, path[i]);
		cout << name << " -> ";
	}
	cout << " end" << endl;
}

//REALTIME UPDATE & DELIVERY LOG
void RealTimeUpdate(string Area) {
	int foodNeed, FoodAvailable, risk;
	bool found = false;
	for (int i = 0; i < n; i++) {
		if (allAreas[i].name == Area) {
			found = true;
			foodNeed = 0;
			FoodAvailable = 1000;
			allAreas[i].foodNeed = foodNeed;
			allAreas[i].availableFood = FoodAvailable;
			int heatindex = allAreas[i].heatIndex;//taking heat index for heap of that area so i can pass in function
			risk = calcAvgRisk(foodNeed, FoodAvailable, heatindex);
			buildMaxHeap(allAreas, n);
			cout << "Details updated successfully!!!" << endl;
			break;
		}
	}
	if (!found) {
		cout << "Error: Couldn't find the area '" << Area << endl;
	}
}

void CreateNode(DeliveryRecord Data) {
	Node* temp = new Node();
	temp->Data = Data;
	temp->Next = NULL;
	Head = temp;
}

void Insert_Begin(DeliveryRecord Data) {
	Node* temp = new Node();
	temp->Data = Data;
	temp->Next = Head;
	Head = temp;
}

void logTransaction(string Area, string donorName, int Quantity, double time) {
	if (Head == NULL) {
		CreateNode({ Area,donorName,Quantity,time });
		cout << "Data saved in record successfully!" << endl;
		return;
	}
	else {
		Insert_Begin({ Area,donorName,Quantity,time });
		cout << "Data saved in record successfully!" << endl;
		return;
	}
}

void displayDeliveryRecord() {
	Node* curr = Head;
	while (curr != NULL) {
		cout << "\n*Area :" << curr->Data.AreaName << endl;
		cout << "*Donor Name:" << curr->Data.DonorName << endl;
		cout << "*Quantity:" << curr->Data.Quantity << endl;
		cout << "*Time:" << curr->Data.Time << endl;
		curr = curr->Next;
	}
}

void AssignFood(string Array[], string Area, string donorName, string FoodName, string FoodExpiry) {
	//This function will take food from donor and check if it's not spolied and then proceed
	string currentDate;
	int Quantity = 0;
	c_start = clock();
	cout << "Enter current date:";
	cin >> currentDate;
	if (FoodExpiry <= currentDate) {
		cout << "Food is Expired!We will not distribute food in " << Area << endl;
		return;
	}
	else {
		selectOptimalDonor(Array, Area, donorName);
		Donor* donor = searchDonor(donorName);
		if (donor != NULL) {
			cout << "Enter Quantity of food:";
			cin >> Quantity;
			cout << "Food taken succesfully from '" << donor->name << "' to deliver!" << endl;
		}
		else {
			cout << "Unable to find donor '" << donorName << "'" << endl;
		}
		RealTimeUpdate(Area);
		c_end = clock();
		double time = (double)(c_end - c_start) / (double)CLOCKS_PER_SEC;
		logTransaction(Area, donorName, Quantity, time);
	}
}

//REPORT GENERATION
void generateReport(Area allAreas[], int n) {
	cout << endl;
	cout << "=====================================================" << endl;
	cout << "         KARACHI FOOD DISTRIBUTION REPORT            " << endl;
	cout << "=====================================================" << endl;
	// emergency status
	if (emergencyMode) {
		cout << "!!! EMERGENCY MODE IS CURRENTLY ACTIVE !!!" << endl;
	}
	else {
		cout << "Emergency Status: All areas normal." << endl;
	}
	cout << "-----------------------------------------------------" << endl;
	// most critical area from heap
	if (heapSize > 0) {
		cout << "Most Critical Area Right Now : " << heap[1].name << endl;
		cout << "Risk Score                   : " << heap[1].risk << endl;
		cout << "Food Needed                  : " << heap[1].foodNeed << " kgs" << endl;
		cout << "Food Available               : " << heap[1].availableFood << " kgs" << endl;
	}
	cout << "-----------------------------------------------------" << endl;
	// total areas and shortage per area
	cout << "Total Areas Registered       : " << n << endl;
	cout << "Areas Left in Queue          : " << heapSize << endl;
	cout << endl;
	cout << "Shortage Per Area:" << endl;
	double totalShortage = 0;
	for (int i = 0; i < n; i++) {
		double shortage = allAreas[i].foodNeed - allAreas[i].availableFood;
		if (shortage < 0) {
			shortage = 0;
		}
		totalShortage += shortage;
		cout << "  " << allAreas[i].name << " : " << shortage << " kgs" << endl;
	}
	cout << "Total Shortage Across All Areas: " << totalShortage << " kgs" << endl;
	cout << endl;
	// donor summary
	cout << "Total Active Donors          : " << getDonorCount() << endl;
	displayDonors();
	cout << endl;
	// delivery records
	cout << "Delivery Transaction Log:" << endl;
	displayDeliveryRecord();
	cout << "=====================================================" << endl;
}

//DONOR INITIALIZATION
void loadAllDonors() {
	// Orangi Town restaurants
	addDonor("Gohar_Restaurant", "Restaurant", "Orangi_Town", 500.0);
	addDonor("Yumz_Restaurant", "Restaurant", "Orangi_Town", 450.0);
	addDonor("Milmasthon_Restaurnat", "Restaurant", "Orangi_Town", 400.0);
	addDonor("Gul_Shinwari_Restaurant", "Restaurant", "Orangi_Town", 350.0);
	addDonor("Baba_Fareed_Restaurant & Persain Darbar", "Restaurant", "Orangi_Town", 300.0);
	// Lyari restaurants
	addDonor("Mama_Fast_Food", "Restaurant", "Lyari", 480.0);
	addDonor("Spicy_Corner", "Restaurant", "Lyari", 420.0);
	addDonor("Jama_Restaurant", "Restaurant", "Lyari", 390.0);
	addDonor("Tandoor_ki_Roti_Mr._Mk", "Restaurant", "Lyari", 310.0);
	addDonor("Chhipa_BarbQ_Restaurant", "Restaurant", "Lyari", 280.0);
	// Korangi restaurants
	addDonor("Noman_Restaurant_Fast_Food_&_BBQ", "Restaurant", "Korangi", 520.0);
	addDonor("Mustafa_Darbar_Restaurant", "Restaurant", "Korangi", 460.0);
	addDonor("Shandaar_Shinwari_BBQ_restaurant", "Restaurant", "Korangi", 410.0);
	addDonor("Boss_Cafe", "Restaurant", "Korangi", 370.0);
	addDonor("BB_Restaurant_&_Cafe", "Restaurant", "Korangi", 330.0);
	// Machar Colony restaurants
	addDonor("Shinwari_Green_Restaurant", "Restaurant", "Machar_Colony", 490.0);
	addDonor("A.K_Mansalwa_Restaurant", "Restaurant", "Machar_Colony", 440.0);
	addDonor("Lala_Hotel", "Restaurant", "Machar_Colony", 400.0);
	addDonor("Afzal_Hotel", "Restaurant", "Machar_Colony", 360.0);
	addDonor("Cafe_Al_Hassan_Restaurant", "Restaurant", "Machar_Colony", 320.0);
	// Sohrab Goth restaurants
	addDonor("Al_Harmain_Restaurant", "Restaurant", "Sohrab_Goth", 510.0);
	addDonor("Geo_Erdogan_Restaurant", "Restaurant", "Sohrab_Goth", 470.0);
	addDonor("Baba_Nazar_khil_Restaurnat", "Restaurant", "Sohrab_Goth", 430.0);
	addDonor("Fayyaz_pakwan_&_Biryani_Center", "Restaurant", "Sohrab_Goth", 380.0);
	addDonor("New_quetta_Hotel", "Restaurant", "Sohrab_Goth", 340.0);
	cout << "All donors loaded successfully!" << endl;
}

//GRAPH INITIALIZATION
void initializeGraphs() {
	// Poverty Area graph (warehouse + 5 poverty areas)
	AddEdge_Area(1, 2, "Poverty_Area");
	AddEdge_Area(1, 6, "Poverty_Area");
	AddEdge_Area(2, 3, "Poverty_Area");
	AddEdge_Area(6, 2, "Poverty_Area");
	AddEdge_Area(2, 4, "Poverty_Area");
	AddEdge_Area(3, 5, "Poverty_Area");
	AddEdge_Area(6, 4, "Poverty_Area");
	AddEdge_Area(2, 5, "Poverty_Area");
	// Orangi Town restaurant graph
	AddEdge_Area(1, 2, "Orangi_Town");
	AddEdge_Area(1, 3, "Orangi_Town");
	AddEdge_Area(1, 6, "Orangi_Town");
	AddEdge_Area(2, 3, "Orangi_Town");
	AddEdge_Area(3, 4, "Orangi_Town");
	AddEdge_Area(4, 5, "Orangi_Town");
	AddEdge_Area(2, 4, "Orangi_Town");
	// Lyari restaurant graph
	AddEdge_Area(1, 2, "Lyari");
	AddEdge_Area(1, 5, "Lyari");
	AddEdge_Area(1, 6, "Lyari");
	AddEdge_Area(2, 3, "Lyari");
	AddEdge_Area(5, 6, "Lyari");
	AddEdge_Area(2, 5, "Lyari");
	// Korangi restaurant graph
	AddEdge_Area(1, 2, "Korangi");
	AddEdge_Area(1, 3, "Korangi");
	AddEdge_Area(1, 6, "Korangi");
	AddEdge_Area(2, 3, "Korangi");
	AddEdge_Area(4, 5, "Korangi");
	AddEdge_Area(5, 6, "Korangi");
	AddEdge_Area(2, 4, "Korangi");
	// Machar Colony restaurant graph
	AddEdge_Area(1, 2, "Machar_Colony");
	AddEdge_Area(1, 3, "Machar_Colony");
	AddEdge_Area(1, 4, "Machar_Colony");
	AddEdge_Area(1, 6, "Machar_Colony");
	AddEdge_Area(2, 3, "Machar_Colony");
	AddEdge_Area(3, 4, "Machar_Colony");
	AddEdge_Area(4, 5, "Machar_Colony");
	// Sohrab Goth restaurant graph
	AddEdge_Area(1, 2, "Sohrab_Goth");
	AddEdge_Area(1, 5, "Sohrab_Goth");
	AddEdge_Area(1, 6, "Sohrab_Goth");
	AddEdge_Area(2, 3, "Sohrab_Goth");
	AddEdge_Area(3, 4, "Sohrab_Goth");
	AddEdge_Area(5, 6, "Sohrab_Goth");
	AddEdge_Area(2, 5, "Sohrab_Goth");
}

//AREA INITIALIZATION
void initializeAreas() {
	//Orangi Town
	allAreas[n].name = "Orangi_Town";
	allAreas[n].population = 2400000;
	allAreas[n].availableFood = 800;
	allAreas[n].foodNeed = 2000;
	allAreas[n].heatIndex = 38.5;
	allAreas[n].risk = calcAvgRisk(allAreas[n].foodNeed, allAreas[n].availableFood, allAreas[n].heatIndex);
	n++;
	//Lyari
	allAreas[n].name = "Lyari";
	allAreas[n].population = 700000;
	allAreas[n].availableFood = 300;
	allAreas[n].foodNeed = 1200;
	allAreas[n].heatIndex = 41.0;
	allAreas[n].risk = calcAvgRisk(allAreas[n].foodNeed, allAreas[n].availableFood, allAreas[n].heatIndex);
	n++;
	//Korangi
	allAreas[n].name = "Korangi";
	allAreas[n].population = 900000;
	allAreas[n].availableFood = 600;
	allAreas[n].foodNeed = 1500;
	allAreas[n].heatIndex = 37.0;
	allAreas[n].risk = calcAvgRisk(allAreas[n].foodNeed, allAreas[n].availableFood, allAreas[n].heatIndex);
	n++;
	//Machar Colony
	allAreas[n].name = "Machar_Colony";
	allAreas[n].population = 500000;
	allAreas[n].availableFood = 100;
	allAreas[n].foodNeed = 900;
	allAreas[n].heatIndex = 42.5;
	allAreas[n].risk = calcAvgRisk(allAreas[n].foodNeed, allAreas[n].availableFood, allAreas[n].heatIndex);
	n++;
	//Sohrab Goth
	allAreas[n].name = "Sohrab_Goth";
	allAreas[n].population = 600000;
	allAreas[n].availableFood = 500;
	allAreas[n].foodNeed = 1100;
	allAreas[n].heatIndex = 36.0;
	allAreas[n].risk = calcAvgRisk(allAreas[n].foodNeed, allAreas[n].availableFood, allAreas[n].heatIndex);
	n++;
	// Build heap from all loaded areas
	buildMaxHeap(allAreas, n);
	cout << "All areas initialized successfully! (" << n << " areas loaded)" << endl;
}

//MENU
void displayMenu(Area allAreas[], int& n) {
	int choice;
	do {
		cout << endl;
		cout << "=====================================================" << endl;
		cout << "       KARACHI FOOD DISTRIBUTION SYSTEM              " << endl;
		cout << "=====================================================" << endl;
		cout << "1.  Area Management" << endl;
		cout << "2.  Donor Management" << endl;
		cout << "3.  Graph & BFS Operations" << endl;
		cout << "4.  Reports & Records" << endl;
		cout << "5.  Exit" << endl;
		cout << "Enter your choice: ";
		cin >> choice;

		if (choice == 1) {
			int areaChoice;
			do {
				cout << endl;
				cout << "=====================================================" << endl;
				cout << "                  AREA MANAGEMENT                    " << endl;
				cout << "=====================================================" << endl;
				cout << "1.  Add Area" << endl;
				cout << "2.  Update Area" << endl;
				cout << "3.  Search Area" << endl;
				cout << "4.  Display All Areas" << endl;
				cout << "5.  Serve Next Critical Area" << endl;
				cout << "6.  Sort Areas by Shortage" << endl;
				cout << "7.  Sort Areas by Supply" << endl;
				cout << "8.  Display High Risk Areas" << endl;
				cout << "0.  Back to Main Menu" << endl;
				cout << endl;
				cout << "Enter your choice: ";
				cin >> areaChoice;

				if (areaChoice == 1) {
					addArea(allAreas, n);
				}
				else if (areaChoice == 2) {
					updateArea(allAreas, n);
				}
				else if (areaChoice == 3) {
					searchArea(allAreas, n);
				}
				else if (areaChoice == 4) {
					displayAreas(allAreas, n);
				}
				else if (areaChoice == 5) {
					serveNextArea(heap, heapSize);
				}
				else if (areaChoice == 6) {
					sortByShortage(allAreas, n);
				}
				else if (areaChoice == 7) {
					sortBySupply(allAreas, n);
				}
				else if (areaChoice == 8) {
					displayHighRisk(allAreas, n);
				}
				else if (areaChoice == 0) {
					cout << "Returning to Main Menu..." << endl;
				}
				else {
					cout << "Invalid choice! Please try again." << endl;
				}
				if (emergencyMode) {
					cout << "!!!        EMERGENCY MODE IS ACTIVE             !!!" << endl;
				}
			} while (areaChoice != 0);
		}

		else if (choice == 2) {
			int donorChoice;

			do {
				cout << endl;
				cout << "=====================================================" << endl;
				cout << "                 DONOR MANAGEMENT                    " << endl;
				cout << "=====================================================" << endl;
				cout << "1.  Display All Donors" << endl;
				cout << "2.  Add Donor" << endl;
				cout << "3.  Search Donor (Linked List)" << endl;
				cout << "4.  Search Donor (BST)" << endl;
				cout << "5.  Delete Donor" << endl;
				cout << "6.  Sort Donors by Quantity" << endl;
				cout << "7.  Back to Main Menu" << endl;
				cout << "Enter your choice: ";
				cin >> donorChoice;

				if (donorChoice == 1) {
					displayDonors();
				}
				else if (donorChoice == 2) {
					string name, type, location;
					double qty;

					cout << "Enter donor name: ";
					cin >> name;

					cout << "Enter type (Restaurant/NGO/Household): ";
					cin >> type;

					cout << "Enter location: ";
					cin >> location;

					cout << "Enter food quantity (kgs): ";
					cin >> qty;

					addDonor(name, type, location, qty);
				}
				else if (donorChoice == 3) {
					string name;

					cout << "Enter donor name to search: ";
					cin.ignore();
					getline(cin, name);

					Donor* d = searchDonor(name);

					if (d != NULL) {
						cout << "Found!" << endl;
						cout << "Name    : " << d->name << endl;
						cout << "Type    : " << d->type << endl;
						cout << "Location: " << d->location << endl;
						cout << "Food Qty: " << d->foodQty << " kgs" << endl;
					}
					else {
						cout << "Donor not found!" << endl;
					}
				}
				else if (donorChoice == 4) {
					string name;

					cout << "Enter donor name to search: ";
					cin.ignore();
					getline(cin, name);

					if (searchBST(bstRoot, name)) {
						cout << "BST Search: '" << name << "' found!" << endl;
					}
					else {
						cout << "BST Search: '" << name << "' not found!" << endl;
					}
				}
				else if (donorChoice == 5) {
					string name;

					cout << "Enter donor name to delete: ";
					getline(cin, name);

					deleteDonor(name);
				}
				else if (donorChoice == 6) {
					sortDonorsByQty();
					displayDonors();
				}
				else if (donorChoice == 7) {
					cout << "Returning to Main Menu..." << endl;
				}
				else {
					cout << "Invalid choice! Please try again." << endl;
				}
				if (emergencyMode) {
					cout << "!!!        EMERGENCY MODE IS ACTIVE             !!!" << endl;
				}
			} while (donorChoice != 7);
		}

		else if (choice == 3) {

			int graphChoice;

			do {
				cout << endl;
				cout << "=====================================================" << endl;
				cout << "                GRAPH & BFS OPERATIONS               " << endl;
				cout << "=====================================================" << endl;
				cout << "1.  Display Poverty Area Graph" << endl;
				cout << "2.  Display Orangi Town Graph" << endl;
				cout << "3.  Display Lyari Graph" << endl;
				cout << "4.  Display Korangi Graph" << endl;
				cout << "5.  Display Machar Colony Graph" << endl;
				cout << "6.  Display Sohrab Goth Graph" << endl;
				cout << "7.  BFS Nearest Donor - Orangi Town" << endl;
				cout << "8.  BFS Nearest Donor - Lyari" << endl;
				cout << "9.  BFS Nearest Donor - Korangi" << endl;
				cout << "10. BFS Nearest Donor - Machar Colony" << endl;
				cout << "11. BFS Nearest Donor - Sohrab Goth" << endl;
				cout << "12. Assign Food Delivery" << endl;
				cout << "0.  Back to Main Menu" << endl;
				cout << "Enter your choice: ";
				cin >> graphChoice;

				if (graphChoice == 1) {
					printGraph(adj_PovertyArea, 6, "Poverty Area", PovertyAreas);
				}
				else if (graphChoice == 2) {
					printGraph(adj_Orangi, 6, "Orangi_Town", OrangiRestaurants);
				}
				else if (graphChoice == 3) {
					printGraph(adj_Lyari, 6, "Lyari", LyariRestaurants);
				}
				else if (graphChoice == 4) {
					printGraph(adj_Korangi, 6, "Korangi", KorangiRestaurants);
				}
				else if (graphChoice == 5) {
					printGraph(adj_Machar, 6, "Machar_Colony", MacharRestaurants);
				}
				else if (graphChoice == 6) {
					printGraph(adj_Sohrab, 6, "Sohrab_Goth", SohrabRestaurants);
				}
				else if (graphChoice == 7) {
					bfsnearest_Donor(adj_Orangi, "Orangi_Town", OrangiRestaurants);
				}
				else if (graphChoice == 8) {
					bfsnearest_Donor(adj_Lyari, "Lyari", LyariRestaurants);
				}
				else if (graphChoice == 9) {
					bfsnearest_Donor(adj_Korangi, "Korangi", KorangiRestaurants);
				}
				else if (graphChoice == 10) {
					bfsnearest_Donor(adj_Machar, "Machar_Colony", MacharRestaurants);
				}
				else if (graphChoice == 11) {
					bfsnearest_Donor(adj_Sohrab, "Sohrab_Goth", SohrabRestaurants);
				}
				else if (graphChoice == 12) {

					int areaSelect;

					cout << endl;
					cout << "Select Area:" << endl;
					cout << "1. Orangi Town" << endl;
					cout << "2. Lyari" << endl;
					cout << "3. Korangi" << endl;
					cout << "4. Machar Colony" << endl;
					cout << "5. Sohrab Goth" << endl;
					cout << "Enter choice: ";
					cin >> areaSelect;

					string donorName, foodName, expiry;

					if (areaSelect == 1) {

						bfsnearest_Donor(adj_Orangi, "Orangi_Town", OrangiRestaurants);

						cout << "Enter donor name: ";
						cin.ignore();
						getline(cin, donorName);

						cout << "Enter food name: ";
						getline(cin, foodName);

						cout << "Enter expiry date: ";
						cin >> expiry;

						AssignFood(OrangiRestaurants, "Orangi_Town", donorName, foodName, expiry);
					}

					else if (areaSelect == 2) {

						bfsnearest_Donor(adj_Lyari, "Lyari", LyariRestaurants);

						cout << "Enter donor name: ";
						cin.ignore();
						getline(cin, donorName);

						cout << "Enter food name: ";
						getline(cin, foodName);

						cout << "Enter expiry date: ";
						cin >> expiry;

						AssignFood(LyariRestaurants, "Lyari", donorName, foodName, expiry);
					}

					else if (areaSelect == 3) {

						bfsnearest_Donor(adj_Korangi, "Korangi", KorangiRestaurants);

						cout << "Enter donor name: ";
						cin.ignore();
						getline(cin, donorName);

						cout << "Enter food name: ";
						getline(cin, foodName);

						cout << "Enter expiry date: ";
						cin >> expiry;

						AssignFood(KorangiRestaurants, "Korangi", donorName, foodName, expiry);
					}

					else if (areaSelect == 4) {

						bfsnearest_Donor(adj_Machar, "Machar_Colony", MacharRestaurants);

						cout << "Enter donor name: ";
						cin.ignore();
						getline(cin, donorName);

						cout << "Enter food name: ";
						getline(cin, foodName);

						cout << "Enter expiry date: ";
						cin >> expiry;

						AssignFood(MacharRestaurants, "Machar_Colony", donorName, foodName, expiry);
					}

					else if (areaSelect == 5) {

						bfsnearest_Donor(adj_Sohrab, "Sohrab_Goth", SohrabRestaurants);

						cout << "Enter donor name: ";
						cin.ignore();
						getline(cin, donorName);

						cout << "Enter food name: ";
						getline(cin, foodName);

						cout << "Enter expiry date: ";
						cin >> expiry;

						AssignFood(SohrabRestaurants, "Sohrab_Goth", donorName, foodName, expiry);
					}

					else {
						cout << "Invalid Area Choice!" << endl;
					}
				}
				else if (graphChoice == 0) {
					cout << "Returning to Main Menu..." << endl;
				}
				else {
					cout << "Invalid choice! Please try again." << endl;
				}
				if (emergencyMode) {
					cout << "!!!        EMERGENCY MODE IS ACTIVE             !!!" << endl;
				}
			} while (graphChoice != 0);
		}

		else if (choice == 4) {

			int reportChoice;

			do {
				cout << endl;
				cout << "=====================================================" << endl;
				cout << "               REPORTS & RECORDS                     " << endl;
				cout << "=====================================================" << endl;
				cout << "1.  Generate Full Report" << endl;
				cout << "2.  View Delivery Records" << endl;
				cout << "3.  Back to Main Menu" << endl;
				cout << "Enter your choice: ";
				cin >> reportChoice;

				if (reportChoice == 1) {
					generateReport(allAreas, n);
				}
				else if (reportChoice == 2) {
					displayDeliveryRecord();
				}
				else if (reportChoice == 3) {
					cout << "Returning to Main Menu..." << endl;
				}
				else {
					cout << "Invalid choice! Please try again." << endl;
				}

			} while (reportChoice != 3);
		}

		else if (choice == 5) {
			cout << "Exiting system. Goodbye!" << endl;
		}

		else {
			cout << "Invalid choice! Please try again." << endl;
		}

	} while (choice != 5);
}

//main
int main() {

	cout << "=====================================================" << endl;
	cout << "          KARACHI FOOD AND HUNGER SECURITY           " << endl;
	cout << "=====================================================" << endl;
	//Initialize graphs
	initializeGraphs();
	//Load all restaurant donors 
	loadAllDonors();
	//Load all 5 poverty areas 
	initializeAreas();
	//Check emergency 
	checkEmergency(allAreas, n);
	//some delivery records 
	logTransaction("Orangi_Town", "Gohar_Restaurant", 200, 0.5);
	logTransaction("Lyari", "Mama_Fast_Food", 150, 0.3);
	logTransaction("Korangi", "Boss_Cafe", 300, 0.7);
	//menu ----
	displayMenu(allAreas, n);

	system("pause");
	return 0;
}
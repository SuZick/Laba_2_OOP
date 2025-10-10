#include "Printing_Devices.h"
#include "Container.h"
#include <iostream>
using namespace std;
int main() {

    Container cont(5);
    Printing_Devices printer1("Epson", deviceType::Inkjet, 10);
	Printing_Devices printer2("HP Laser 436", deviceType::Laser, 20);
	Printing_Devices printer3("Canon Pixma", deviceType::Inkjet, 5);
	Printing_Devices printer4("Brother HL", deviceType::ThreeD, 0);

	cout << "Adding printers to container..." << endl;
	cont.add(printer1);
	cont.add(printer2);
	cont.add(printer3);
	cont.add(printer4);

	cout << "Trying to add another printer beyond capacity..." << endl;
	cont.add(printer1);

	cout << "Deleting printer at index 1..." << endl;
	cont.remove(1);
	
	cout << "Trying to delete printer at invalid index 10..." << endl;
	cout << cont.remove(10) << endl;

	cout << "Sorting printers by paper count..." << endl;
	cont.sort_by_paper_count();
	cont.display();

	cout << "Finding device with type Inkjet..." << endl;
	int index = cont.search_by_type(deviceType::Inkjet);
	cout << "Find device with type Inkjet at index: " << index << endl;

	cout << "Finding device with model HP Laser 436" << endl;
	index = cont.find_index_by_condition("HP Laser 436");// ��������������� �����
	cout << "Find device with model HP Laser 436 at index: " << index << endl;

	cout << "Get and Display array devices..." << endl;
	Printing_Devices* array = cont.to_array();
	Container::print_array(array, cont.get_size());
	delete[] array;

	cout << "Test of empty container..." << endl;
	Container empty(3);
	empty.display();
	empty.search_by_type(deviceType::Inkjet);
	Printing_Devices* arr = empty.to_array();
	Container::print_array(arr, empty.get_size());
	delete[] arr;

    return 0;
}
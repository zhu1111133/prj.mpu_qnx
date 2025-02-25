/*
 ============================================================================
 Project	 	: P18-0452
 Name        	: Mock_Class.cpp
 Author      	: seneos GmbH - DST
 Date			: 03.12.18
 Version     	: 0.2
 Git commit		:
 Copyright   	: copyright 2018 - seneos GmbH
 Description 	: Testproject for gmock functions
				  This file contains the class definition used by gmock framework for the C++ programming language.
 ============================================================================
 */
/** @file Mock_Class.cpp
 * /brief
 *
 * @addtogroup Mock_Class
 *
 * | Version | Date       | Description                                   	| Author         |
 * | :----:  | :--------  | :-----------------------------------          	| :------------- |
 * | 0.1     | 24.11.18   | Initial Version of Test Class Header File      	| D. Stolp   	 |
 * | 0.2     | 11.12.18   | Rework Layout and grouping				      	| M. Ruebesam  	 |
 *
 * @{
 */



#include "Mock_Class.h"
#include <iostream>
using namespace std;

Mock_Class::Mock_Class() {
	// TODO Auto-generated constructor stub

}

Mock_Class::Mock_Class(int init_value) {
	private_var = init_value;
	// TODO Auto-generated constructor stub
}

Mock_Class::~Mock_Class() {
	// TODO Auto-generated destructor stub
}

bool Mock_Class::setValue(int new_value){
	private_var = new_value;
	return true;
}

int Mock_Class::getValue(){
	cout << " class method " << endl;
	return private_var;
}


void Mock_Class::increment(int value){
	private_var += value;
}

int Mock_Class::overload_fct(int x){
	return x + 1;
}

int  Mock_Class::overload_fct(double x){
	return (int) x + 2;
}

const int  Mock_Class::constantFct(){
	return 42;
}

bool Mock_Class::operator == (const Mock_Class& rhs){
	if (private_var == rhs.private_var){
		return true;
	}
	else{
		return false;
	}
}

bool Mock_Class::operator < (const Mock_Class& rhs){

	if(private_var  < rhs.private_var){
		return true;
	}
	else{
		return false;
	}
}

bool passStruct(testStruct_t struct_bla){
	return true;
}

/** @} */


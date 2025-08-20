// OOPS Project.cpp : Defines the entry point for the console application.
//

#include "stdafx.h"
#include<iostream>
#include<string>
using namespace std;


class Account           //Base class 
{
protected:
	string acc_title;
	int serial_number;
	string accout_number;
	double balance;
public:
	Account():acc_title("N/A"),serial_number(0),accout_number("N/A"),balance(0.0)
	{}
	Account(string ac_t,int sr_no,string acc_no,double bal):acc_title(ac_t),serial_number(sr_no),accout_number(acc_no),balance(bal)
	{}

	virtual void debit(double amount)
		
	{
		if(amount<=balance)
			balance-=amount;
		
	}
	virtual void credit(double amount)
	{
		balance +=amount;
	}

	virtual void calculateInterest()=0;

	void DisplayBalance()  const
	{
		cout<<"Account Title: "<<acc_title<<endl;
		cout<<"Account Number: "<<accout_number<<endl;
		cout<<"Balance :"<<balance<<endl;

	}
};

class PlusAccount:public Account
{
private:
	double interest_rate;
public:
	PlusAccount():Account(),interest_rate(0.0)
	{}
	PlusAccount(string ac_t,int sr_no,string acc_no,double bal,double int_rate ):Account(ac_t,sr_no,acc_no,bal),interest_rate(0.0)
	{}

	void calculateInterest()     //override
	{
		double interestAmount;
		interestAmount=(balance*(interest_rate/100));
		credit(interestAmount);
	}

};

class FreedomAccount:public Account
{
private:
	double transactionFee;
public:
	FreedomAccount():Account(),transactionFee(0.0)
	{}
	FreedomAccount(string ac_t,int sr_no,string acc_no,double bal,double trans_fee):Account(ac_t,sr_no,acc_no,bal),transactionFee(trans_fee)
	{}

	void credit(double amount)  //override
	{
		balance+=(amount - transactionFee);
	}
	void debit(double amount)   //override
	{
		if(amount + transactionFee <= balance)
			balance -=(amount + transactionFee);
	}

	void calculateInterest()  //override
	{
		double InterestAmount;
		credit(InterestAmount);
	}


};

int _tmain(int argc, _TCHAR* argv[])
{
	Account* acc[10];
	int numAccounts=0;
	
	char choice;
	int i,n=0,en= 0;

	for(i=0;i<10;i++)
	{
	cout<<"*****Enter choice*****\n"<<"Choose Account Type : (P for Plus Account , F for Freedom Account):  ";
	cin>>choice;

	if(numAccounts<10)
	{
	string title,number;
	int serial;
	double balance,interest,fee,rate;

	cout<<"Enter Account Title :";
	cin.ignore();
	getline(cin,title);


	cout<<"Enter Serial Number :";
	cin>>serial;

	cout<<"Enter Account Number :";
	cin.ignore();
	getline(cin,number);

	cout<<"Enter Initial Balance :";
	cin>>balance;

	if(choice =='P' || choice =='p')
	{
		cout<<"Enter Interest Rate: ";
		cin>>rate;

		acc[numAccounts]= new PlusAccount(title,serial,number,balance,rate);	
	}

	else if(choice=='F' || choice== 'f')
	{
		cout<<"Enter Transaction Fee: ";
		cin>>fee;

		cout<<"Enter Interest Amount: ";
		cin>>interest;

		acc[numAccounts]= new FreedomAccount(title,serial,number,balance,fee);
	}
	else
	{
		cout<<"Invalid Choice. Try Again "<<endl;
		i--;
		continue;
	}

	numAccounts++;
	}
	else
	{
		cout<<"More Accounts cannot be created.Limit is set to 10\n";
	}
	for(n=0;n<numAccounts;n++)
	{
	acc[n]->credit(1000);
	acc[n]->debit(100);
	acc[n]->calculateInterest();
	acc[n]->DisplayBalance();
	}
	
	cout<<"Do you want to continue ?  1: Continue, 2: Exit ";
	cin>>en;
}
while(en==1);
	
	
	system("pause");
	return 0;
	}


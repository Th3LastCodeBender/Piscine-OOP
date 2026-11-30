#include "../Bank/Bank.hpp"

long	Bank::updateAverage(Bank::Account &acc)
{
	long	total;

	total = acc._averageBalance * acc._operations + acc._balance;
	acc._operations++;
	acc._averageBalance = total / acc._operations;
	return (acc._averageBalance);
}

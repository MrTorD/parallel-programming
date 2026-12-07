#include "City.h"
#include "EconomyErrors.h"
#include "MembersData.h"
#include <gtest/gtest.h>
#include <thread>

void DDosBank(Bank& bank, AccountId id)
{
	for (int i = 0; i < 100'000; i++)
	{
		bank.DepositMoney(id, 1);
		bank.WithdrawMoney(id, 1);
	}
}

TEST(Bank, DDosBank)
{
	Bank bank(2'000'000);
	auto id = bank.OpenAccount();

	{
		std::vector<std::jthread> threads;
		for (int i = 0; i < 8; i++)
		{
			threads.emplace_back(DDosBank, std::ref(bank), id);
		}
	}

	ASSERT_EQ(bank.BalancesSum() + bank.GetCash(), 2'000'000);
	ASSERT_EQ(bank.GetOperationsCount(), 1'600'000);
}

int main(int argc, char* argv[])
{
	testing::InitGoogleTest(&argc, argv);
	return RUN_ALL_TESTS();
}
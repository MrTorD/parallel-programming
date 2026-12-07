#pragma once

#include "Bank.h"
#include "EconomyErrors.h"
#include "EconomyMember.h"

#include <iostream>

Action HOMER_ACTION = [](MembersMap& members, Bank& bank, int, bool isLoud) {
	EconomyMember& homer = members.at(MemberKey::Homer);
	EconomyMember& marge = members.at(MemberKey::Marge);
	EconomyMember& lisa = members.at(MemberKey::Lisa);
	EconomyMember& bart = members.at(MemberKey::Bart);
	EconomyMember& burns = members.at(MemberKey::Burns);

	Money forMarge = 30;
	Money forBart = 10;
	Money forLisa = 10;
	Money forBurns = 20;

	auto totalSpends = forMarge + forBart + forLisa + forBurns;

	auto cash = homer.GetCash();
	auto id = homer.GetAccountId();
	if (!id.has_value())
	{
		throw CitySimulationError("Homer's account doesn't exist. Check if initalization was done properly");
	}

	auto balance = bank.GetAccountBalance(id.value());

	if (cash + balance < totalSpends)
	{
		if (isLoud)	std::cout << "Homer's skipping move\n";
		return;
	}

	auto margeId = marge.GetAccountId();
	auto burnsId = burns.GetAccountId();

	if (!margeId.has_value() || !burnsId.has_value())
	{
		throw CitySimulationError("Marge's or Burn's account doesn't exist. Check if initalization was done properly");
	}

	if (balance < forMarge + forBurns)
	{
		auto deposit = forMarge + forBurns - balance;
		if (isLoud) std::cout << "Homer's deposing: " << deposit << "\n";
		homer.DepositCash(bank, deposit);
	}


	if (isLoud) std::cout << "Homer's doing transaction to Marge: " << forMarge << "\n";
	bank.SendMoney(id.value(), margeId.value(), forMarge);
	if (isLoud) std::cout << "Homer's doing transaction to Burns: " << forMarge << "\n";
	bank.SendMoney(id.value(), burnsId.value(), forBurns);

	if (cash < forLisa + forBart)
	{
		homer.Withdraw(bank, forLisa + forBart - cash);
		if (isLoud) std::cout << "Homer's withdrawing: " << forLisa + forBart - cash << "\n";
		homer.GiveCash(bart, forBart);
		if (isLoud) std::cout << "Homer's giving cash to Bart: " << forBart << "\n";
		homer.GiveCash(lisa, forLisa);
		if (isLoud) std::cout << "Homer's giving cash to Lisa: " << forLisa << "\n";
	}
};

Action MARGE_ACTION = [](MembersMap& members, Bank& bank, int, bool isLoud) {
	EconomyMember& marge = members.at(MemberKey::Marge);
	EconomyMember& apu = members.at(MemberKey::Apu);

	Money forApu = 15;

	auto id = marge.GetAccountId();
	auto apuId = apu.GetAccountId();
	if (!id.has_value() || !apuId.has_value())
	{
		throw CitySimulationError("Marge's or Apu's account doesn't exist. Check if initalization was done properly");
	}

	auto cash = marge.GetCash();
	auto balance = bank.GetAccountBalance(id.value());

	if (cash + balance < forApu)
	{
		if (isLoud) std::cout << "Marge's skipping move\n";
		return;
	}

	if (balance < forApu)
	{
		auto deposit = forApu - balance;
		if (isLoud) std::cout << "Marge's depositing " << deposit << "\n";
		marge.DepositCash(bank, deposit);
	}

	bank.SendMoney(id.value(), apuId.value(), forApu);
	if (isLoud) std::cout << "Marge's doing transaction to Apu: " << forApu << "\n";
};

Action BART_ACTION = [](MembersMap& members, Bank&, int, bool isLoud) {
	EconomyMember& bart = members.at(MemberKey::Bart);
	EconomyMember& apu = members.at(MemberKey::Apu);

	Money forApu = 15;

	auto cash = bart.GetCash();
	if (cash < forApu)
	{
		if (isLoud) std::cout << "Bart's skipping move\n";
		return;
	}

	bart.GiveCash(apu, forApu);
	if (isLoud) std::cout << "Bart's giving cash to Apu" << forApu << "\n";
};

Action LISA_ACTION = [](MembersMap& members, Bank&, int, bool isLoud) {
	EconomyMember& lisa = members.at(MemberKey::Lisa);
	EconomyMember& apu = members.at(MemberKey::Apu);

	Money forApu = 15;

	auto cash = lisa.GetCash();
	if (cash < forApu)
	{
		if (isLoud) std::cout << "Lisa's skipping move\n";
		return;
	}

	lisa.GiveCash(apu, forApu);
	if (isLoud) std::cout << "Lisa's giving cash to Apu: " << forApu << "\n";
};

Action APU_ACTION = [](MembersMap& members, Bank& bank, int, bool isLoud) {
	EconomyMember& apu = members.at(MemberKey::Apu);
	EconomyMember& burns = members.at(MemberKey::Burns);

	Money forBurns = 200;

	auto id = apu.GetAccountId();
	auto burnsId = burns.GetAccountId();

	if (!id.has_value() || !burnsId.has_value())
	{
		throw CitySimulationError("Burns' or Apu's account doesn't exist. Check if initalization was done properly");
	}

	auto cash = apu.GetCash();
	if (cash > 0)
	{
		if (isLoud) std::cout << "Apu's deposting: " << cash << "\n";
		apu.DepositCash(bank, cash);
	}

	auto balance = bank.GetAccountBalance(id.value());

	if (balance < forBurns)
	{
		if (isLoud) std::cout << "Apu's skipping move\n";
		return;
	}

	if (isLoud) std::cout << "Apu's sending money to Burns: " << forBurns << "\n";
	bank.SendMoney(id.value(), burnsId.value(), forBurns);
};

Action BURNS_ACTION = [](MembersMap& members, Bank& bank, int, bool isLoud) {
	EconomyMember& burns = members.at(MemberKey::Burns);
	EconomyMember& homer = members.at(MemberKey::Homer);

	Money forHomer = 50;
	Money forWaylon = 5;

	auto totalSpends = forHomer + forWaylon;

	auto id = burns.GetAccountId();
	auto homerId = homer.GetAccountId();

	if (!id.has_value() || !homerId.has_value())
	{
		throw CitySimulationError("Burns' or Homer's account doesn't exist. Check if initalization was done properly");
	}

	auto cash = burns.GetCash();
	auto balance = bank.GetAccountBalance(id.value());

	if (cash + balance < totalSpends)
	{
		if (isLoud) std::cout << "Burns's skipping move\n";
		return;
	}

	if (balance < totalSpends)
	{
		auto deposit = totalSpends - balance;
		if (isLoud) std::cout << "Burns's deposting: " << deposit << "\n";
		burns.DepositCash(bank, deposit);
	}

	if (isLoud) std::cout << "Burns' sending money to Homer: " << forHomer << "\n";
	bank.SendMoney(id.value(), homerId.value(), forHomer);
};
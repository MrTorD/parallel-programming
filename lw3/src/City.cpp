#include "City.h"

#include "Bank.h"
#include "EconomyErrors.h"
#include "MembersData.h"
#include <format>
#include <iostream>
#include <thread>

City::City(const std::vector<MemberData>& membersData, const std::set<MemberKey>& membersWithoutAccount, Money cashPerPerson, bool isParallel, bool isLoud)
	: m_isParallel(isParallel)
	, m_isLoud(isLoud)
	, m_members(CreateMembers(membersData, cashPerPerson))
	, m_bank(CountCash())
	, m_currDay(0)
{
	m_startCapital = m_bank.GetCash();
	OpenAccounts(membersWithoutAccount);
}

std::ostream& City::StartSimulation(std::ostream& output, std::chrono::seconds duration)
{
	std::chrono::time_point startTime = std::chrono::steady_clock::now();

	while (std::chrono::steady_clock::now() - startTime < std::chrono::nanoseconds(duration))
	{
		try
		{
			SimulateMove(output);
		}
		catch (const EconomyMemberActionError& e)
		{
			throw CitySimulationError(e.what());
		}
		catch (const BankOperationError& e)
		{
			throw CitySimulationError(e.what());
		}
		catch (const std::out_of_range& e)
		{
			throw CitySimulationError(e.what());
		}
	}

	return output;
}

void City::DoAction(MemberKey key, const EconomyMember& member, std::ostream& output)
{
	if (m_isLoud)
	{
		output << std::format("\n{} before move:\n", member.GetName());
		PrintMemberMoney(output, member);
	}

	member.DoAction(m_members, m_bank, m_currDay, m_isLoud);

	if (m_isLoud)
	{
		output << std::format("{} after move:\n", member.GetName());
		PrintMemberMoney(output, member);
	}
}

std::ostream& City::SimulateMove(std::ostream& output)
{
	if (m_isParallel)
	{
		std::vector<std::jthread> threads;
		for (auto& [name, member] : m_members)
		{
			threads.emplace_back(&City::DoAction, this, name, std::ref(member), std::ref(output));
		}
	}
	else
	{
		for (auto& [name, member] : m_members)
		{
			DoAction(name, member, output);
		}
	}

	return output;
}

std::ostream& City::PrintSimulationResult(std::ostream& output) const
{
	output << "\nSIMULATION RESULT:\n";

	auto bankCash = m_bank.GetCash();
	output << "Total cash owned by people: " << CountCash() << "\n";
	output << "Total cash registered in bank: " << bankCash << "\n";

	auto balancesSum = m_bank.BalancesSum();
	output << std::format("Balances sum: {}\n", balancesSum);
	output << std::format("Total money:: {}\n", bankCash + balancesSum);
	output << std::format("Start capital: {}\n", m_startCapital);
	output << std::format("IsParallel: {}\n", m_isParallel ? "true" : "false");
	output << std::format("Operations count: {}\n", m_bank.GetOperationsCount());

	return output;
}

MembersMap City::CreateMembers(const std::vector<MemberData>& membersData, Money cashPerPerson)
{
	MembersMap members;

	for (const auto& [key, name, action] : membersData)
	{
		members.insert({ key, EconomyMember(name, cashPerPerson, action) });
	}

	return members;
}

Money City::CountCash() const
{
	Money cash = 0;
	for (const auto& [name, member] : m_members)
	{
		cash += member.GetCash();
	}

	return cash;
}

void City::OpenAccounts(const std::set<MemberKey>& excludedMembers)
{
	for (auto& [name, member] : m_members)
	{
		if (excludedMembers.count(name))
		{
			continue;
		}

		auto id = m_bank.OpenAccount();
		member.SetAccountId(id);
	}
}

std::ostream& City::PrintMemberMoney(std::ostream& output, const EconomyMember& member)
{
	auto cash = member.GetCash();
	output << "Cash: " << cash << "\n";

	auto id = member.GetAccountId();
	if (id.has_value())
	{
		auto balance = m_bank.GetAccountBalance(id.value());
		output << "Balance: " << balance << "\n";
		output << "Total: " << balance + cash << "\n";
	}
	else
	{
		output << "Balance: Doesn't have account\n";
		output << "Total: " << cash << "\n";
	}

	return output;
}

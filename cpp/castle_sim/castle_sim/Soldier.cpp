#include "Soldier.hpp"

Soldier::Soldier(const std::string& name, const std::string& weapon)
    : BaseResident(name), m_weapon(weapon)
{
    std::cout << "[Soldier] Воин " << name << " вооружен: " << m_weapon << "\n";
}

Soldier::~Soldier() noexcept { std::cout << "[Soldier] Воин уничтожен\n"; }

std::string Soldier::GetProfession() const { return "Воин"; }

void Soldier::Work() { std::cout << GetName() << " тренируется с " << m_weapon << ".\n"; }

std::string Soldier::Describe() const
{
    return BaseResident::Describe() + " | Профессия: " + GetProfession() + ", Оружие: " + m_weapon;
}// LR7 

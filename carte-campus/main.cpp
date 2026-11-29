#include "carte_campus.hpp"

#include <exception>
#include <print>

int main()
{
    try {
        CarteCampus carte{"C-000123", "UIN-2026-001"};
        carte.recharger(5'000);

        if (!carte.payer(1'500, "Cafétéria")) {
            std::println("Paiement refusé");
        }
        if (!carte.payer(4'000, "Reprographie")) {
            std::println("Paiement de 4 000 F refusé : solde insuffisant ({} F)", carte.solde());
        }

        std::println("\nHistorique de la carte {} :", carte.numero());
        for (const auto& [type, montant, libelle, soldeApres] : carte.historique()) {
            std::println("{:<10} {:>+8} F   solde {:>7} F",
                         libelle, type == TypeOperation::Recharge ? montant : -montant,
                         soldeApres);
        }

        carte.bloquer();
        carte.recharger(1'000); // lève std::logic_error
    } catch (const std::exception& e) {
        std::println(stderr, "Erreur : {}", e.what());
    }
}

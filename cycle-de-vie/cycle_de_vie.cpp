#include <exception>
#include <memory>
#include <print>
#include <stdexcept>
#include <string>
#include <string_view>
#include <utility>
#include <vector>

/// Traceur de cycle de vie : affiche chaque construction, copie et destruction.
class Traceur {
public:
    explicit Traceur(std::string nom) : nom_{std::move(nom)}
    {
        if (!muet) {
            std::println("  + construction de {}", nom_);
        }
    }

    Traceur(const Traceur& autre) : nom_{autre.nom_}
    {
        ++nbCopies;
        if (!muet) {
            std::println("  ~ copie de {}", nom_);
        }
    }

    Traceur& operator=(const Traceur&) = default;

    ~Traceur()
    {
        if (!muet) {
            std::println("  - destruction de {}", nom_);
        }
    }

    static inline bool muet{false};
    static inline int nbCopies{0};

private:
    std::string nom_;
};

/// Section 8.12.2 : des attributs dans une classe.
class Salle {
public:
    Salle() : tableau_{"tableau"}, projecteur_{"projecteur"} { std::println("  Salle prête"); }
    ~Salle() { std::println("  Salle fermée"); }

private:
    Traceur tableau_;
    Traceur projecteur_;
};

/// Partie B : un constructeur qui échoue.
class Fragile {
public:
    explicit Fragile(bool echouer) : premier_{"premier"}, second_{"second"}
    {
        if (echouer) {
            throw std::runtime_error("échec du constructeur");
        }
    }
    ~Fragile() { std::println("  corps du destructeur de Fragile"); }

private:
    Traceur premier_;
    Traceur second_;
};

void partieA()
{
    std::println("=== Partie A : objets simples ===");

    std::println("--- A.1 : Salle (les attributs, puis le corps ; destruction à l'envers) ---");
    {
        Salle s;
        std::println("  cours");
    }

    std::println("--- A.2 : un temporaire lié à une référence constante vit aussi longtemps que la référence ---");
    {
        const Traceur& ref = Traceur{"prolongé"};
        std::println("  la référence est utilisée, le temporaire est encore vivant");
        (void)ref;
    } // sans const : erreur de compilation (un temporaire ne se lie pas à une référence non constante)

#ifdef FUITE
    std::println("--- A.3 : new sans delete (fuite) ---");
    Traceur* p = new Traceur{"fuite"};
    (void)p;
#endif

    std::println("--- A.4 : make_unique (détruit automatiquement à la fin du bloc) ---");
    {
        auto p2 = std::make_unique<Traceur>("dynamique");
        std::println("  fin du bloc");
    }
}

void essayerFragile(bool echouer)
{
    try {
        Fragile f{echouer};
        std::println("  Fragile construit ; fin du bloc");
    } catch (const std::exception& e) {
        std::println("  exception : {}", e.what());
    }
}

void partieB()
{
    std::println("\n=== Partie B : exceptions pendant la construction ===");
    std::println("--- B.1 : Fragile f{{true}} ---");
    essayerFragile(true);
    std::println("--- B.2 : Fragile f{{false}} ---");
    essayerFragile(false);
}

void compter(std::string_view titre, auto remplir)
{
    Traceur::muet = true;
    Traceur::nbCopies = 0;
    {
        std::vector<Traceur> v;
        remplir(v);
    }
    Traceur::muet = false;
    std::println("  {:<34} : {} copie(s)", titre, Traceur::nbCopies);
}

void partieC()
{
    std::println("\n=== Partie C : objets dans un std::vector ===");
    compter("1 : push_back sans reserve", [](auto& v) {
        v.push_back(Traceur{"A"});
        v.push_back(Traceur{"B"});
        v.push_back(Traceur{"C"});
    });
    compter("2 : push_back avec reserve", [](auto& v) {
        v.reserve(3);
        v.push_back(Traceur{"A"});
        v.push_back(Traceur{"B"});
        v.push_back(Traceur{"C"});
    });
    compter("3 : emplace_back sans reserve", [](auto& v) {
        v.emplace_back("A");
        v.emplace_back("B");
        v.emplace_back("C");
    });
    compter("4 : emplace_back avec reserve", [](auto& v) {
        v.reserve(3);
        v.emplace_back("A");
        v.emplace_back("B");
        v.emplace_back("C");
    });
}

int main()
{
    partieA();
    partieB();
    partieC();
}

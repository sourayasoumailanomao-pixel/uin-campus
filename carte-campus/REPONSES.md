# TP — Carte de campus : réponses aux questions de conception

1. **Invariants** : le numéro et le matricule ne sont pas vides ; le solde est positif ou
   nul ; le solde est égal à la somme des recharges moins la somme des paiements de
   l'historique ; le dernier `soldeApres` de l'historique est égal au solde courant.
2. **Solde insuffisant → `false`, montant négatif → exception** : un solde insuffisant est
   une situation normale de la vie d'une carte, l'appelant doit s'y attendre et la traiter
   (d'où un `bool` marqué `[[nodiscard]]`). Un montant négatif ou une opération sur une carte
   bloquée révèlent une erreur de l'appelant : l'exception la signale sans qu'on puisse
   l'ignorer.
3. **Pas de `setSolde`** : il permettrait de fixer n'importe quel solde, y compris négatif,
   et de désynchroniser le solde et l'historique. Le solde ne change que par des opérations
   métier (`recharger`, `payer`), qui garantissent la cohérence.
4. **`Operation` : struct** : c'est un simple enregistrement de données, sans invariant
   propre ; c'est `CarteCampus` qui garantit la cohérence de son historique. `historique()`
   ne donne qu'un accès en lecture : personne ne peut ajouter une fausse opération.

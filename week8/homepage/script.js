/**
 * Script JavaScript pour le projet Homepage CS50
 * Semaine 8 - Gestion du formulaire de contact et animations
 */

// Attendre que le DOM soit entierement charge avant d'executer le code
document.addEventListener('DOMContentLoaded', function() {

    // === Gestion de la soumission du formulaire de contact ===
    // Recuperer le formulaire par son identifiant
    const form = document.getElementById('contact-form');

    // Verifier que le formulaire existe sur la page courante (il n'est que sur contact.html)
    if (form) {
        // Ecouter l'evenement de soumission du formulaire
        form.addEventListener('submit', function(e) {
            // Empecher le comportement par defaut (rechargement de la page)
            e.preventDefault();

            // Afficher un message de confirmation a l'utilisateur
            const feedback = document.getElementById('form-feedback');
            feedback.textContent = 'Thank you for your message!';
            feedback.style.color = 'green';
            feedback.style.fontWeight = 'bold';

            // Reinitialiser les champs du formulaire
            form.reset();
        });
    }

    // === Animation de defilement pour les cartes de competences ===
    // Selectionner toutes les cartes de competences
    const cards = document.querySelectorAll('.skill-card');

    // Creer un observateur d'intersection pour detecter quand les cartes
    // entrent dans la zone visible de l'ecran (viewport)
    const observer = new IntersectionObserver(function(entries) {
        entries.forEach(function(entry) {
            // Quand une carte devient visible, appliquer l'animation d'apparition
            if (entry.isIntersecting) {
                entry.target.style.opacity = '1'; // Rendre visible
                entry.target.style.transform = 'translateY(0)'; // Retour a la position normale
            }
        });
    });

    // Initialiser chaque carte : invisible et decalee vers le bas
    // puis l'enregistrer aupres de l'observateur pour surveiller sa visibilite
    cards.forEach(function(card) {
        card.style.opacity = '0'; // Invisible au depart
        card.style.transform = 'translateY(20px)'; // Decalee de 20px vers le bas
        card.style.transition = 'opacity 0.5s, transform 0.5s'; // Transition fluide de 0.5 seconde
        observer.observe(card); // Commencer a observer cette carte
    });
});

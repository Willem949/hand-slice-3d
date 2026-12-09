#ifndef PROJECTILEMODEL_H
#define PROJECTILEMODEL_H

#include <QVector3D>
#include <QList>

// Énumération définissant les différents états possibles d'un projectile
enum ProjectileState
{
    ACTIVE,  // Le projectile est en vol et intact
    CUT,     // Le projectile a été coupé en deux parties
    INACTIVE // Le projectile doit être supprimé du jeu
};

// Énumération des différents types de projectiles disponibles
enum ProjectileType
{
    BASIC_SPHERE,        // Projectile sphérique basique
    SPIKY_APPLE,         // Pomme avec des pics
    EXPLOSIVE_PINEAPPLE, // Ananas avec effet explosif
    SEGMENTED_ORANGE,    // Orange avec segments
    SHARP_BANANA,        // Banane avec bords tranchants
    NUM_PROJECTILE_TYPES // Nombre total de types de projectiles
};

// Structure représentant une moitié de projectile après découpe
struct ProjectilePiece
{
    QVector3D position;     // Position actuelle dans l'espace 3D
    QVector3D velocity;     // Vecteur de vitesse actuel
    QVector3D normal;       // Normale du plan de coupe
    float lifetime;         // Durée de vie depuis la découpe
    bool isUpperHalf;       // True pour la moitié supérieure, false pour l'inférieure
    QVector3D rotationAxis; // Axe autour duquel le morceau tourne
    float rotationAngle;    // Angle actuel de rotation en degrés
    float rotationSpeed;    // Vitesse de rotation en degrés par seconde
};

// Structure principale représentant un projectile dans le jeu
struct Projectile
{
    QVector3D position;          // Position actuelle
    QVector3D velocity;          // Vitesse actuelle
    float lifetime;              // Temps depuis le lancement
    ProjectileState state;       // État du projectile
    ProjectileType type;         // Type de projectile
    QList<QVector3D> trajectory; // Historique des positions
    bool passedThroughCylinder;  // Indique si le projectile a traversé le cylindre sans être coupé
    bool missedCut;              // Indique si le projectile est déjà passé par la zone cible sans être coupé

    // Propriétés de rotation
    QVector3D rotationAxis; // Axe de rotation du projectile
    float rotationAngle;    // Angle de rotation actuel en degrés
    float rotationSpeed;    // Vitesse de rotation en degrés par seconde

    // Pour les projectiles coupés
    ProjectilePiece pieces[2]; // Les deux morceaux résultants
    QVector3D cutPosition;     // Position où le projectile a été coupé
    QVector3D cutNormal;       // Normal du plan de coupe (perpendiculaire au disque)
};

// Structure définissant l'animation du katana lors d'une coupe
struct KatanaAnimation
{
    bool active;             // Indique si l'animation est en cours
    float progress;          // Progression de l'animation (de 0.0 à 1.0)
    QVector3D startPosition; // Position de départ du katana
    QVector3D endPosition;   // Position finale du katana
    QVector3D cutNormal;     // Normale du plan de coupe
    float angleOffset;       // Décalage aléatoire de l'orientation du katana
    float length;            // Longueur du katana
    float animationDuration; // Durée de l'animation en secondes
};

#endif // PROJECTILEMODEL_H
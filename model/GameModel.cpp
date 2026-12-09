#include "../model/GameModel.h"
#include <QRandomGenerator>
#include <QDebug>
#include <QtMath>

GameModel::GameModel(QObject *parent)
    : QObject(parent),
      score(0),
      highScore(0),
      immersiveMode(false),
      cylinderVisible(true),
      projectileSpawningPaused(false),
      launchInterval(3000),
      targetPosition(0.0f, 1.0f, -1.0f),  // Position cible mise à jour (plus proche de la caméra)
      spawnPosition(0.0f, 0.1f, 9.0f)     // Centre de la zone verte
{
}

GameModel::~GameModel()
{
    // Aucune ressource à libérer explicitement
}

void GameModel::incrementScore()
{
    score++;
    if (score > highScore) {
        highScore = score;
    }
    
    emit scoreChanged(score, highScore);
}

void GameModel::resetGame()
{
    qDebug() << "Game reset - Final score:" << score;

    // Vérifier si le score actuel est un high score avant de réinitialiser
    if (score > highScore) {
        highScore = score;
    }

    // Réinitialiser le score à 0
    score = 0;

    // Réinitialiser l'intervalle de lancement à la valeur par défaut
    launchInterval = 3000;

    // Émettre des signaux pour les mises à jour de l'interface utilisateur
    emit scoreChanged(score, highScore);
    emit gameReset();

    // Effacer tous les projectiles actifs
    projectiles.clear();
}

void GameModel::addProjectile(const Projectile& p)
{
    projectiles.append(p);
}

void GameModel::removeProjectile(int index)
{
    if (index >= 0 && index < projectiles.size()) {
        projectiles.removeAt(index);
    }
}

void GameModel::updateProjectiles(float deltaTime)
{
    // Mettre à jour la position et l'état de chaque projectile
    for (int i = 0; i < projectiles.size(); i++) {
        updateProjectileState(projectiles[i], deltaTime);
    }
    
    // Nettoyer les projectiles inactifs
    for (int i = projectiles.size() - 1; i >= 0; i--) {
        if (projectiles[i].state == INACTIVE) {
            projectiles.removeAt(i);
        }
    }
}

void GameModel::updateProjectileState(Projectile& p, float deltaTime)
{
    if (p.state == ACTIVE) {
        // Mettre à jour la durée de vie
        p.lifetime += deltaTime;

        // Mettre à jour la position en fonction de la vitesse et de la gravité
        QVector3D oldPosition = p.position;
        p.position += p.velocity * deltaTime;
        p.velocity.setY(p.velocity.y() - 9.8f * deltaTime); // Appliquer la gravité
        
        // Mettre à jour l'angle de rotation
        p.rotationAngle += p.rotationSpeed * deltaTime;
        // Garder l'angle dans la plage [0, 360)
        while (p.rotationAngle >= 360.0f) {
            p.rotationAngle -= 360.0f;
        }

        // Stocker la position dans l'historique de trajectoire
        if (p.lifetime < 5.0f && 
            (p.trajectory.isEmpty() || 
             (p.position - p.trajectory.last()).length() > 0.1f)) {
            p.trajectory.append(p.position);
        }

        // IMPORTANT: Vérifier la collision avec le disque
        checkDiskCollision(p, oldPosition);
        
        // Vérifier si le projectile a traversé la zone cible sans être coupé
        // Cette vérification se fait en comparant la position Z actuelle et précédente par rapport à la cible
        if (!p.missedCut && oldPosition.z() >= targetPosition.z() && p.position.z() < targetPosition.z()) {
            // Le projectile vient de traverser le plan Z de la cible sans être coupé
            p.missedCut = true;
            qDebug() << "Projectile missed cut at position:" << p.position;
            // Réinitialiser le score puisque le joueur a manqué un projectile
            resetGame();
        }

        // Vérifier si le projectile est hors limites
        if (isProjectileOutOfBounds(p)) {
            p.state = INACTIVE;
        }
    }
    else if (p.state == CUT) {
        // Mettre à jour les deux morceaux
        for (int i = 0; i < 2; i++) {
            p.pieces[i].lifetime += deltaTime;
            p.pieces[i].position += p.pieces[i].velocity * deltaTime;
            p.pieces[i].velocity.setY(p.pieces[i].velocity.y() - 9.8f * deltaTime);
            
            // Mettre à jour la rotation des morceaux
            p.pieces[i].rotationAngle += p.pieces[i].rotationSpeed * deltaTime;
            while (p.pieces[i].rotationAngle >= 360.0f) {
                p.pieces[i].rotationAngle -= 360.0f;
            }
        }

        // Vérifier si les deux morceaux sont hors limites
        bool allPiecesOutOfBounds = true;
        for (int i = 0; i < 2; i++) {
            // Un morceau est considéré comme hors limites s'il tombe à -1.0 ou en-dessous
            if (p.pieces[i].position.y() > -1.0f) {
                allPiecesOutOfBounds = false;
                break;
            }
        }

        if (allPiecesOutOfBounds) {
            p.state = INACTIVE;
        }
    }
}

bool GameModel::isProjectileOutOfBounds(const Projectile& p) const
{
    // Un projectile est hors limites s'il est tombé sous le sol
    if (p.position.y() < -1.0f) {
        return true;
    }

    // Ou s'il est trop loin dans n'importe quelle direction
    if (p.position.x() < -10.0f || p.position.x() > 10.0f ||
        p.position.z() < -10.0f || p.position.z() > 20.0f) {
        return true;
    }

    return false;
}

void GameModel::cutProjectile(int index, const QVector3D& cutPos, const QVector3D& cutNormal)
{
    if (index < 0 || index >= projectiles.size() || projectiles[index].state != ACTIVE) {
        return;
    }

    Projectile& p = projectiles[index];
    
    // Marquer le projectile comme coupé
    p.state = CUT;
    p.cutPosition = cutPos;
    p.cutNormal = cutNormal;

    qDebug() << "Cutting projectile at position:" << cutPos
             << "with normal:" << cutNormal
             << "Velocity before cut:" << p.velocity;

    // Incrémenter le score lorsqu'un projectile est coupé
    incrementScore();

    // Calculer un vecteur perpendiculaire au plan de coupe et à la gravité
    QVector3D gravityDir(0.0f, -1.0f, 0.0f);
    QVector3D sideVector = QVector3D::crossProduct(cutNormal, gravityDir).normalized();

    // Si le vecteur latéral est proche de zéro (coupe verticale), utiliser un autre axe
    if (sideVector.length() < 0.001f) {
        sideVector = QVector3D::crossProduct(cutNormal, QVector3D(1.0f, 0.0f, 0.0f)).normalized();
    }

    // Initialiser les deux morceaux
    for (int i = 0; i < 2; i++) {
        p.pieces[i].position = cutPos;
        p.pieces[i].lifetime = 0.0f;
        p.pieces[i].normal = cutNormal;
        p.pieces[i].isUpperHalf = (i == 1);

        // Initialiser la rotation pour les morceaux coupés
        // Créer un nouvel axe de rotation aléatoire
        float rx = QRandomGenerator::global()->generateDouble() * 2.0f - 1.0f;
        float ry = QRandomGenerator::global()->generateDouble() * 2.0f - 1.0f;
        float rz = QRandomGenerator::global()->generateDouble() * 2.0f - 1.0f;
        p.pieces[i].rotationAxis = QVector3D(rx, ry, rz).normalized();

        // Commencer avec l'angle de rotation actuel du projectile
        p.pieces[i].rotationAngle = p.rotationAngle;

        // Vitesses de rotation plus élevées pour les morceaux coupés (effet plus dramatique)
        p.pieces[i].rotationSpeed = 360.0f + QRandomGenerator::global()->generateDouble() * 360.0f;

        // Direction de séparation pour chaque morceau (opposée l'une à l'autre)
        QVector3D separationDir;

        // Ajouter un facteur aléatoire à la séparation
        float randomFactor = QRandomGenerator::global()->generateDouble() * 0.5f + 0.75f;
        float randomAngle = QRandomGenerator::global()->generateDouble() * M_PI * 0.25f;
        
        // Rotation aléatoire du vecteur latéral
        QVector3D rotatedSideVector = sideVector;
        if (i == 0) {
            // Rotation dans le sens horaire
            float cosAngle = cos(-randomAngle);
            float sinAngle = sin(-randomAngle);
            rotatedSideVector = QVector3D(
                cosAngle * sideVector.x() + sinAngle * sideVector.z(),
                sideVector.y(),
                -sinAngle * sideVector.x() + cosAngle * sideVector.z()
            );
        } else {
            // Rotation dans le sens antihoraire
            float cosAngle = cos(randomAngle);
            float sinAngle = sin(randomAngle);
            rotatedSideVector = QVector3D(
                cosAngle * sideVector.x() + sinAngle * sideVector.z(),
                sideVector.y(),
                -sinAngle * sideVector.x() + cosAngle * sideVector.z()
            );
        }

        // Direction de séparation combinant plusieurs facteurs
        if (i == 0) {
            separationDir = -cutNormal * 0.2f + rotatedSideVector;
        } else {
            separationDir = cutNormal * 0.2f - rotatedSideVector;
        }

        // Normaliser et appliquer l'impulsion de séparation avec facteur aléatoire
        separationDir.normalize();
        float separationForce = 2.0f * randomFactor;
        
        // Conserver une partie de la vitesse originale et ajouter l'impulsion de séparation
        p.pieces[i].velocity = p.velocity * 0.7f + separationDir * separationForce;

        // Ajouter une composante de rotation avec un peu d'aléatoire
        float verticalImpulse = (i == 0 ? 1.0f : -0.5f) * (QRandomGenerator::global()->generateDouble() * 0.5f + 0.75f);
        p.pieces[i].velocity.setY(p.pieces[i].velocity.y() + verticalImpulse);
    }

    // Enregistrer des informations sur les nouveaux morceaux
    qDebug() << "Created two projectile pieces:";
    for (int i = 0; i < 2; i++) {
        qDebug() << "  Piece" << i + 1
                 << "Initial velocity:" << p.pieces[i].velocity
                 << "Is upper half:" << p.pieces[i].isUpperHalf;
    }
}

void GameModel::checkDiskCollision(Projectile& p, const QVector3D& oldPosition)
{
    // Ne pas vérifier la collision si le projectile est déjà passé par le cylindre
    if (p.passedThroughCylinder) {
        return;
    }
    
    // Calculer le vecteur de mouvement pour ce pas de temps
    QVector3D moveVector = p.position - oldPosition;
    float moveLength = moveVector.length();
    
    // Si le déplacement est trop petit, ignorer la vérification
    if (moveLength < 0.001f) {
        return;
    }
    
    // Normaliser le vecteur de déplacement
    QVector3D moveDir = moveVector / moveLength;
    
    // Rayon du projectile (pour la détection de collision)
    float projectileRadius = 0.1f;
    
    // Vérifier plusieurs points le long du trajet
    const int numSamples = 10; // Nombre de points à tester
    
    for (int i = 0; i <= numSamples; ++i) {
        float t = i / (float)numSamples;
        QVector3D testPos = oldPosition + moveVector * t;
        
        // Calculer la distance au plan du disque
        float distToPlane = QVector3D::dotProduct(testPos - diskPosition, diskNormal);
        
        // Si le projectile est proche du plan du disque
        if (std::abs(distToPlane) < projectileRadius) {
            // Projeter sur le plan du disque
            QVector3D projPoint = testPos - distToPlane * diskNormal;
            
            // Vérifier si la projection est dans le rayon du disque
            if ((projPoint - diskPosition).length() < diskRadius + projectileRadius) {
                // Projectile coupé!
                // Trouver l'index de ce projectile dans la liste
                int projectileIndex = -1;
                for (int j = 0; j < projectiles.size(); ++j) {
                    if (&p == &projectiles[j]) {
                        projectileIndex = j;
                        break;
                    }
                }
                
                if (projectileIndex >= 0) {
                    qDebug() << "Collision avec le disque détectée à" << testPos << "- Index du projectile:" << projectileIndex;
                    cutProjectile(projectileIndex, testPos, diskNormal);
                    emit projectileCut(testPos, diskNormal);
                    return;
                }
            }
        }
    }
    
    // Vérifier si le projectile a traversé le cylindre sans être coupé
    // (Cette partie reste inchangée si présente ailleurs)
}

// Surcharge de la méthode toggleImmersiveMode pour émettre le signal
void GameModel::toggleImmersiveMode()
{
    immersiveMode = !immersiveMode;
    emit immersiveModeChanged(immersiveMode);
    qDebug() << "Mode immersif:" << (immersiveMode ? "Activé" : "Désactivé");
}

// Surcharge de la méthode setImmersiveMode pour émettre le signal
void GameModel::setImmersiveMode(bool enabled)
{
    if (immersiveMode != enabled) {
        immersiveMode = enabled;
        emit immersiveModeChanged(immersiveMode);
    }
}

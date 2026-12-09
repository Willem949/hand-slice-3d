#include "../controller/GameController.h"
#include <QDebug>
#include <QRandomGenerator>
#include <QVector3D>
#include <QtMath>
#include <QDir>

GameController::GameController(GameModel* gameModel, PlayerModel* playerModel, QObject *parent)
    : QObject(parent),
      gameModel(gameModel),
      playerModel(playerModel),
      handController(nullptr)
{
    // Connecter les timers aux slots appropriés
    connect(&launchTimer, &QTimer::timeout, this, &GameController::launchProjectile);
    connect(&handDetectionTimer, &QTimer::timeout, this, &GameController::processNextHandFrame);
}

GameController::~GameController()
{
    // Le handController est géré par ce contrôleur, donc il doit être supprimé ici
    delete handController;
}

void GameController::initialize()
{
    // Initialiser le contrôleur de main
    handController = new HandController();
    
    // Configurer les chemins pour la détection de main
    QDir baseDir = QDir::current();
    QString cascadeFilePath = baseDir.absoluteFilePath("palm.xml");
    QString videoFilePath = baseDir.absoluteFilePath("main.mp4");
    
    // Initialiser le détecteur de main
    if (handController->initialize(cascadeFilePath, videoFilePath)) {
        // Connecter le signal de mise à jour de position de la main
        connect(handController, &HandController::handPositionChanged,
                this, &GameController::updateHandFromDetection);
                
        // Le signal frameProcessed sera connecté dans MainWindow
        // pour afficher le flux vidéo
        
        qDebug() << "Contrôleur de main initialisé avec succès";
    } else {
        qDebug() << "Échec de l'initialisation du contrôleur de main";
    }
}

void GameController::startGame()
{
    // Démarrer le lancement de projectiles selon l'intervalle défini dans le modèle
    if (!launchTimer.isActive()) {
        launchTimer.start(gameModel->getLaunchInterval());
        qDebug() << "Lancement de projectiles démarré avec un intervalle de" << gameModel->getLaunchInterval() << "ms";
    }
}

void GameController::stopGame()
{
    // Arrêter le lancement de projectiles
    if (launchTimer.isActive()) {
        launchTimer.stop();
        qDebug() << "Lancement de projectiles arrêté";
    }
    
    // Arrêter la détection de main si elle est active
    if (handDetectionTimer.isActive()) {
        handDetectionTimer.stop();
        if (handController) {
            handController->stop();
        }
        qDebug() << "Hand detector stopped";
        qDebug() << "Passage au contrôle de main par clavier";
    }
}

void GameController::toggleHandDetection()
{
    if (playerModel) {
        HandControlMode currentMode = playerModel->getHandControlMode();
        
        if (currentMode == KEYBOARD_CONTROL) {
            // Passer à la détection vidéo
            playerModel->setHandControlMode(VIDEO_DETECTION);
            if (handController) {
                // S'assurer que le label vidéo est visible
                QLabel* videoLabel = findVideoOutputLabel();
                if (videoLabel) {
                    videoLabel->setVisible(true);
                    videoLabel->raise();
                    videoLabel->update();
                    qDebug() << "Label vidéo activé et mis au premier plan. Visible:" << videoLabel->isVisible();
                }
                
                handController->start();
                handDetectionTimer.start(33); // ~30 FPS pour la détection
                
                // Vérifier si la détection est démarrée correctement
                if (handController->isRunning()) {
                    qDebug() << "Détection de main démarrée avec succès (MODE=" << playerModel->getHandControlMode() << ")";
                    
                    // Forcer le traitement d'une frame immédiatement pour mettre à jour l'affichage
                    processNextHandFrame();
                } else {
                    qDebug() << "ERREUR: Échec du démarrage de la détection de main";
                }
            } else {
                qDebug() << "ERREUR: HandController non initialisé";
            }
        } else {
            // Revenir au contrôle clavier
            playerModel->setHandControlMode(KEYBOARD_CONTROL);
            if (handController) {
                handController->stop();
                handDetectionTimer.stop();
                
                // Optionnel: cacher le label vidéo quand on repasse en mode clavier
                QLabel* videoLabel = findVideoOutputLabel();
                if (videoLabel) {
                    videoLabel->setText("Mode clavier actif");
                }
            }
            qDebug() << "Détection de main arrêtée, passage au contrôle par clavier (MODE=" << playerModel->getHandControlMode() << ")";
        }
    } else {
        qDebug() << "ERREUR: PlayerModel non initialisé";
    }
}

// Méthode helper pour trouver le label vidéo dans l'application
QLabel* GameController::findVideoOutputLabel()
{
    // Parcourir les widgets de l'application pour trouver le label vidéo
    QWidgetList widgets = QApplication::topLevelWidgets();
    for (QWidget* widget : widgets) {
        if (QMainWindow* mainWindow = qobject_cast<QMainWindow*>(widget)) {
            // Chercher les dock widgets
            QList<QDockWidget*> docks = mainWindow->findChildren<QDockWidget*>();
            for (QDockWidget* dock : docks) {
                // Chercher les QLabel dans ce dock
                QList<QLabel*> labels = dock->findChildren<QLabel*>();
                for (QLabel* label : labels) {
                    // Vérifier si ce label a une taille minimale correspondant au label vidéo
                    if (label->minimumSize().width() >= 320 && label->minimumSize().height() >= 240) {
                        return label;
                    }
                }
            }
        }
    }
    return nullptr;
}

void GameController::toggleProjectileSpawning()
{
    // Inverser l'état de pause dans le modèle
    bool paused = !gameModel->isProjectileSpawningPaused();
    gameModel->setProjectileSpawningPaused(paused);
    
    // Arrêter ou démarrer le timer en fonction de l'état
    if (paused) {
        if (launchTimer.isActive()) {
            launchTimer.stop();
        }
        qDebug() << "Lancement de projectiles mis en pause";
    } else {
        if (!launchTimer.isActive()) {
            launchTimer.start(gameModel->getLaunchInterval());
        }
        qDebug() << "Lancement de projectiles repris";
    }
}

void GameController::launchProjectile()
{
    // Ne pas lancer de projectiles si le lancement est en pause
    if (gameModel->isProjectileSpawningPaused()) {
        return;
    }
    
    // Créer un nouveau projectile selon le modèle
    Projectile newProjectile;
    
    // Sélectionner un type aléatoire - la méthode getNumProjectileTypes n'existe pas, utilisons une valeur fixe
    newProjectile.type = static_cast<ProjectileType>(QRandomGenerator::global()->bounded(5)); // Supposant 3 types
    
    // Positionner au point de départ
    newProjectile.position = gameModel->getSpawnPosition();
    newProjectile.lifetime = 0.0f;
    newProjectile.state = ACTIVE;
    newProjectile.passedThroughCylinder = false;
    newProjectile.missedCut = false;  // Initialiser missedCut à false
    
    // Initialiser les propriétés de rotation
    float rx = QRandomGenerator::global()->generateDouble() * 2.0f - 1.0f;
    float ry = QRandomGenerator::global()->generateDouble() * 2.0f - 1.0f;
    float rz = QRandomGenerator::global()->generateDouble() * 2.0f - 1.0f;
    newProjectile.rotationAxis = QVector3D(rx, ry, rz).normalized();
    newProjectile.rotationAngle = 0.0f;
    
    // Vitesse de rotation aléatoire entre 180 et 360 degrés par seconde
    newProjectile.rotationSpeed = 180.0f + QRandomGenerator::global()->generateDouble() * 180.0f;
    
    // Ajouter de l'aléatoire à la position de départ
    float randX = (QRandomGenerator::global()->generateDouble() * 2.0 - 1.0) * 1.0f;
    float randZ = (QRandomGenerator::global()->generateDouble() * 1.0 - 0.5) * 1.0f;
    newProjectile.position.setX(gameModel->getSpawnPosition().x() + randX);
    newProjectile.position.setZ(gameModel->getSpawnPosition().z() + randZ);
    
    // Calculer une cible sur le cylindre - la méthode getCylinderRadius n'existe pas, utilisons une valeur fixe
    QVector3D targetOnCylinder = calculateTargetOnCylinder(1.0f); // Supposant un rayon de 1.0
    
    // Calculer la durée du vol
    float time = 0.9f + QRandomGenerator::global()->generateDouble() * 0.3f; // 0.9 à 1.2 secondes
    
    // Calculer la vélocité nécessaire pour atteindre la cible
    QVector3D toTarget = targetOnCylinder - newProjectile.position;
    
    // Composantes horizontales (constantes)
    float vx = toTarget.x() / time;
    float vz = toTarget.z() / time;
    
    // Composante verticale avec arc réduit mais tenant compte de la gravité
    float vy = (targetOnCylinder.y() - newProjectile.position.y() + 0.5f * 9.8f * time * time) / time;
    
    // Appliquer la vélocité
    newProjectile.velocity = QVector3D(vx, vy, vz);
    
    // Ajouter le projectile au modèle
    gameModel->addProjectile(newProjectile);
    
    qDebug() << "Nouveau projectile lancé depuis:" << newProjectile.position
             << "ciblant le cylindre à la position:" << targetOnCylinder
             << "avec vélocité:" << newProjectile.velocity;
}

void GameController::launchTestProjectile()
{
    // Créer un projectile qui vise directement la position de la main
    Projectile newProjectile;
    
    // Type de projectile aléatoire - la méthode getNumProjectileTypes n'existe pas, utilisons une valeur fixe
    newProjectile.type = static_cast<ProjectileType>(QRandomGenerator::global()->bounded(3)); // Supposant 3 types
    
    // Position de départ avec variation aléatoire
    float randomX = QRandomGenerator::global()->generateDouble() * 1.0f - 0.5f;
    float randomY = QRandomGenerator::global()->generateDouble() * 0.5f;
    float randomZ = QRandomGenerator::global()->generateDouble() * 1.0f - 0.5f;
    
    newProjectile.position = QVector3D(randomX, 1.0f + randomY, 1.0f + randomZ);
    newProjectile.lifetime = 0.0f;
    newProjectile.state = ACTIVE;
    newProjectile.passedThroughCylinder = false;
    newProjectile.missedCut = false;  // Initialiser missedCut à false
    
    // Initialiser les propriétés de rotation
    float rx = QRandomGenerator::global()->generateDouble() * 2.0f - 1.0f;
    float ry = QRandomGenerator::global()->generateDouble() * 2.0f - 1.0f;
    float rz = QRandomGenerator::global()->generateDouble() * 2.0f - 1.0f;
    newProjectile.rotationAxis = QVector3D(rx, ry, rz).normalized();
    newProjectile.rotationAngle = 0.0f;
    
    // Vitesse de rotation plus élevée pour les projectiles de test
    newProjectile.rotationSpeed = 360.0f + QRandomGenerator::global()->generateDouble() * 180.0f;
    
    // Calculer la position de la main sur le cylindre
    float handAngle = playerModel->getHandAngle();
    float handHeight = playerModel->getHandHeight();
    float cylinderRadius = 1.0f; // Supposant un rayon de 1.0 car getCylinderRadius n'existe pas
    
    float x = cylinderRadius * cos(handAngle);
    float z = cylinderRadius * sin(handAngle) - 1.0f; // Ajusté pour la position du cylindre à z=-1
    QVector3D handPosition(x, handHeight, z);
    
    // Ajouter une petite variation pour la précision
    float targetVariationX = QRandomGenerator::global()->generateDouble() * 0.05f - 0.025f;
    float targetVariationY = QRandomGenerator::global()->generateDouble() * 0.05f - 0.025f;
    QVector3D targetPoint = handPosition + QVector3D(targetVariationX, targetVariationY, 0);
    
    // Calculer la vélocité pour un tir direct avec une trajectoire plus plate
    QVector3D toTarget = targetPoint - newProjectile.position;
    float distance = toTarget.length();
    
    // Calculer la durée du vol basée sur la distance
    float time = distance / 7.0f;
    
    // Calculer le vecteur direct avec une compensation minimale de la gravité
    QVector3D direction = toTarget.normalized();
    float speed = 7.0f; // Vitesse plus rapide pour un chemin plus direct
    
    // Appliquer une compensation de gravité minimale
    float gravityCompensation = 0.5f * 9.8f * time;
    
    // Construire le vecteur de vélocité avec un ajustement vertical minimal
    float vx = direction.x() * speed;
    float vz = direction.z() * speed;
    float vy = direction.y() * speed + gravityCompensation;
    
    newProjectile.velocity = QVector3D(vx, vy, vz);
    
    // Ajouter le projectile au modèle
    gameModel->addProjectile(newProjectile);
    
    qDebug() << "Projectile test lancé depuis:" << newProjectile.position
             << "ciblant la main à:" << targetPoint
             << "avec vélocité:" << newProjectile.velocity
             << "durée du vol:" << time << "secondes"
             << "type:" << newProjectile.type;
}

void GameController::updateHandFromDetection(QPointF normalizedPos)
{
    // Ne mettre à jour la position de la main que si en mode de détection vidéo
    if (playerModel->getHandControlMode() != VIDEO_DETECTION) {
        return;
    }
    
    // Convertir la position normalisée (0.0-1.0) en position de main
    // Position X (gauche-droite) correspond à handAngle (PI/4 à 3PI/4)
    float handAngle = M_PI / 4 + normalizedPos.x() * (M_PI / 2);
    
    // Position Y (haut-bas) correspond à handHeight (0.5 à 1.5)
    float handHeight = (1.0f - normalizedPos.y()) * 1.0f + 0.5f;
    
    // Limiter les valeurs aux plages valides
    handAngle = qBound(static_cast<float>(M_PI/4), handAngle, static_cast<float>(3*M_PI/4));
    handHeight = qBound(0.5f, handHeight, 1.5f);
    
    // Mettre à jour la position de la main dans le modèle
    playerModel->setHandAngle(handAngle);
    playerModel->setHandHeight(handHeight);
}

void GameController::processNextHandFrame()
{
    if (handController) {
        // Demander au contrôleur de main de traiter la prochaine frame
        handController->processFrame();
    }
}

QVector3D GameController::calculateTargetOnCylinder(float cylinderRadius)
{
    // Choisir un angle aléatoire dans la plage du quart de cylindre
    float targetAngle = M_PI/4 + QRandomGenerator::global()->generateDouble() * (M_PI/2);
    
    // Choisir une hauteur aléatoire dans la plage du cylindre
    float targetHeight = 0.5f + QRandomGenerator::global()->generateDouble() * 1.0f; // Entre 0.5f et 1.5f
    
    // Calculer le point cible sur le cylindre, ajusté pour le cylindre à z=-1
    float targetX = cylinderRadius * cos(targetAngle);
    float targetZ = cylinderRadius * sin(targetAngle) - 1.0f; // Ajusté pour le cylindre à z=-1
    
    return QVector3D(targetX, targetHeight, targetZ);
}

void GameController::setCylinderIntersection(Projectile& projectile, const QVector3D& intersection, const QVector3D& normal)
{
    // Marquer le projectile comme coupé
    projectile.state = CUT;
    projectile.cutPosition = intersection;
    projectile.cutNormal = normal;
    
    // Incrémente le score dans le modèle de jeu
    gameModel->incrementScore();
    
    // Émet le signal de projectile coupé
    emit projectileCut(intersection, normal);
    
    // Calculer un vecteur perpendiculaire au plan de coupe et à la gravité
    QVector3D gravityDir(0.0f, -1.0f, 0.0f);
    QVector3D sideVector = QVector3D::crossProduct(normal, gravityDir).normalized();
    
    // Si le vecteur latéral est proche de zéro (coupe verticale), utiliser un autre axe
    if (sideVector.length() < 0.001f) {
        sideVector = QVector3D(1.0f, 0.0f, 0.0f);
    }
    
    // Initialiser les deux morceaux
    float pieceSpread = 0.15f; // Distance de séparation des pièces
    float pieceImpulse = 0.6f; // Force d'impulsion
    
    // Premier morceau (moitié supérieure)
    projectile.pieces[0].position = intersection - sideVector * pieceSpread;
    projectile.pieces[0].velocity = projectile.velocity * 0.7f - sideVector * pieceImpulse;
    projectile.pieces[0].rotationAxis = QVector3D::crossProduct(normal, sideVector).normalized();
    projectile.pieces[0].rotationAngle = projectile.rotationAngle;
    projectile.pieces[0].rotationSpeed = projectile.rotationSpeed * 1.5f;
    projectile.pieces[0].normal = normal;
    projectile.pieces[0].isUpperHalf = true;
    
    // Second morceau (moitié inférieure)
    projectile.pieces[1].position = intersection + sideVector * pieceSpread;
    projectile.pieces[1].velocity = projectile.velocity * 0.7f + sideVector * pieceImpulse;
    projectile.pieces[1].rotationAxis = QVector3D::crossProduct(normal, -sideVector).normalized();
    projectile.pieces[1].rotationAngle = projectile.rotationAngle;
    projectile.pieces[1].rotationSpeed = projectile.rotationSpeed * 1.5f;
    projectile.pieces[1].normal = normal;
    projectile.pieces[1].isUpperHalf = false;
}

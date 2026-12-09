#include "../controller/HandController.h"
#include <QDebug>
#include <QDir>

HandController::HandController(QObject *parent) 
    : QObject(parent), handDetector(nullptr)
{
}

HandController::~HandController()
{
    delete handDetector;
}

bool HandController::initialize(const QString& cascadeFilePath, const QString& videoFilePath)
{
    // Créer le détecteur de main
    handDetector = new HandDetector(this);
    
    // Debug des chemins
    qDebug() << "Recherche du fichier cascade à:" << cascadeFilePath;
    qDebug() << "Utilisation de la webcam (ou fichier vidéo en secours):" << videoFilePath;
    
    // Initialiser le détecteur avec le fichier cascade et la webcam (ou vidéo en secours)
    if (handDetector->initialize(cascadeFilePath.toStdString(), videoFilePath.toStdString())) {
        // Connecter les signaux pour les mises à jour de position de la main
        connect(handDetector, &HandDetector::handPositionChanged,
                this, &HandController::handPositionChanged);
                
        // Connecter le signal pour les mises à jour des frames pour afficher la vidéo
        connect(handDetector, &HandDetector::frameProcessed,
                this, &HandController::frameProcessed);

        qDebug() << "HandController initialisé avec succès";
        return true;
    } else {
        qDebug() << "Échec de l'initialisation du HandController";
        delete handDetector;
        handDetector = nullptr;
        return false;
    }
}

void HandController::start()
{
    if (handDetector) {
        handDetector->start();
        qDebug() << "Détection de main démarrée";
    }
}

void HandController::stop()
{
    if (handDetector) {
        handDetector->stop();
        qDebug() << "Détection de main arrêtée";
    }
}

bool HandController::processFrame()
{
    if (handDetector && handDetector->isRunning()) {
        bool result = handDetector->processFrame();
        if (result) {
            qDebug() << "Frame traitée par le HandDetector";
            // Émettre explicitement le signal frameProcessed avec la trame actuelle
            emit this->frameProcessed(handDetector->getCurrentFrame());
        } else {
            qDebug() << "Échec du traitement de frame par HandDetector";
        }
        return result;
    }
    return false;
}

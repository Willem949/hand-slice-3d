#ifndef HANDCONTROLLER_H
#define HANDCONTROLLER_H

#include <QObject>
#include <QPointF>
#include "../backup/detecthand.h"

// Classe gérant la détection de main via la caméra
class HandController : public QObject
{
    Q_OBJECT

public:
    explicit HandController(QObject *parent = nullptr);
    ~HandController();

    // Initialisation et contrôle
    bool initialize(const QString &cascadeFilePath, const QString &videoFilePath); // Initialise la détection
    void start();                                                                  // Démarre la détection
    void stop();                                                                   // Arrête la détection

    // Traitement des images
    bool processFrame();                                                                                           // Traite une image de la caméra
    bool isRunning() const { return handDetector && handDetector->isRunning(); }                                   // Vérifie si la détection est active
    const cv::Mat &getCurrentFrame() const { return handDetector ? handDetector->getCurrentFrame() : emptyFrame; } // Récupère l'image courante

signals:
    void handPositionChanged(QPointF normalizedPos); // Signal émis quand la position de la main change
    void frameProcessed(const cv::Mat &frame);       // Signal émis quand une image est traitée

private:
    HandDetector *handDetector; // Module de détection de main
    cv::Mat emptyFrame;         // Image vide (utilisée quand pas de détection)
};

#endif // HANDCONTROLLER_H

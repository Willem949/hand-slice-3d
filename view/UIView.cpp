#include "../view/UIView.h"
#include <QVBoxLayout>
#include <QTimer>
#include <QDebug>

UIView::UIView(QObject *parent)
    : QObject(parent),
      scoreLabel(nullptr),
      highScoreLabel(nullptr),
      videoOutputLabel(nullptr)
{
    // Initialiser la police pour les scores
    scoreFont = QFont("Arial", 14, QFont::Bold);
}

UIView::~UIView()
{
    // Les labels appartiennent au widget parent et seront nettoyés automatiquement
}

void UIView::initialize(QWidget* parentWidget)
{
    // Créer les labels de score
    scoreLabel = new QLabel("Score: 0", parentWidget);
    scoreLabel->setFont(scoreFont);
    scoreLabel->setAlignment(Qt::AlignCenter);
    scoreLabel->setMinimumWidth(150);

    highScoreLabel = new QLabel("High Score: 0", parentWidget);
    highScoreLabel->setFont(scoreFont);
    highScoreLabel->setAlignment(Qt::AlignCenter);
    highScoreLabel->setMinimumWidth(150);

    // Créer le label pour l'affichage de la vidéo
    videoOutputLabel = new QLabel("Waiting for video", parentWidget);
    videoOutputLabel->setAlignment(Qt::AlignCenter);
    videoOutputLabel->setMinimumSize(320, 240);
    videoOutputLabel->setVisible(true); // S'assurer que le label est visible
    videoOutputLabel->setStyleSheet("QLabel { background-color: black; color: white; }"); // Ajouter un fond noir pour mieux voir la vidéo

    qDebug() << "Interface utilisateur initialisée avec video label visible:" << videoOutputLabel->isVisible();
}

void UIView::updateScoreDisplay(int score, int highScore)
{
    if (scoreLabel && highScoreLabel) {
        scoreLabel->setText(QString("Score: %1").arg(score));
        highScoreLabel->setText(QString("High Score: %1").arg(highScore));
    }
}

void UIView::showGameResetIndicator()
{
    if (scoreLabel) {
        // Effet visuel pour indiquer la réinitialisation du jeu
        scoreLabel->setStyleSheet("QLabel { color: red; }");
        QTimer::singleShot(1000, this, [this]() {
            scoreLabel->setStyleSheet("");
        });
    }
}

void UIView::onScoreChanged(int newScore, int highScore)
{
    updateScoreDisplay(newScore, highScore);
}

void UIView::onGameReset()
{
    showGameResetIndicator();
}

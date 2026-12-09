// mainwindow.cpp (simplifié)
#include "mainwindow.h"
#include <QVBoxLayout>
#include <QHBoxLayout>
#include <QDockWidget>
#include <QFont>
#include <QTimer>
#include <QDebug>
#include <QDir>

MainWindow::MainWindow(QWidget *parent)
    : QMainWindow(parent)
{
    // Initialiser les modèles
    gameModel = new GameModel(this);
    playerModel = new PlayerModel(this);
    
    // Initialiser les composants de vue
    uiView = new UIView(this);
    // Initialiser l'interface utilisateur avec un parent widget
    uiView->initialize(this);
    glRenderer = new GLRenderer(this);  // Créer GLRenderer avec seulement le parent
    
    // Configurer les relations entre les modèles et la vue
    glRenderer->setGameModel(gameModel);
    glRenderer->setPlayerModel(playerModel);

    glRenderer->setVideoOutputLabel(uiView->getVideoOutputLabel());
    
    // Initialiser les contrôleurs
    gameController = new GameController(gameModel, playerModel, this);
    inputController = new InputController(gameModel, playerModel, gameController, this);
    
    // Définir le GameController pour GLRenderer
    glRenderer->setGameController(gameController);
    
    // Connecter les signaux/slots pour la mise à jour du jeu
    connect(gameModel, &GameModel::scoreChanged, this, &MainWindow::updateScoreDisplay);
    connect(gameModel, &GameModel::gameReset, this, &MainWindow::resetGame);
    
    // Utiliser une lambda pour adapter les paramètres entre le signal et le slot
    connect(gameController, &GameController::projectileCut, 
            glRenderer, &GLRenderer::playKatanaAnimation);
    
    // Connecter les signaux/slots pour l'entrée utilisateur
    connect(glRenderer, &GLRenderer::keyPressed, inputController, &InputController::handleKeyPress);
    connect(glRenderer, &GLRenderer::mousePressed, inputController, &InputController::handleMousePress);
    connect(glRenderer, &GLRenderer::mouseReleased, inputController, &InputController::handleMouseRelease);
    connect(glRenderer, &GLRenderer::mouseMoved, inputController, &InputController::handleMouseMove);
    
    // Configurer la détection de main après avoir initialisé le jeu
    gameController->initialize();
    
    // Obtenir le contrôleur de main et connecter les signaux
    HandController* handController = gameController->getHandController();
    if (handController) {
        // Connecter le signal frameProcessed à GLRenderer pour afficher le flux vidéo
        connect(handController, &HandController::frameProcessed, glRenderer, &GLRenderer::updateVideoDisplay);
        
        qDebug() << "MainWindow: Signal handController::frameProcessed connecté à GLRenderer::updateVideoDisplay";
    } else {
        qDebug() << "ERREUR: Impossible d'obtenir le HandController depuis gameController";
    }
    
    // Configurer l'interface utilisateur
    QDockWidget *videoDock = new QDockWidget("Détection de Main", this);
    
    // Créer un widget conteneur pour le dock
    QWidget* dockContent = new QWidget(this);
    QVBoxLayout* layout = new QVBoxLayout(dockContent);
    
    // Ajouter les éléments de score au layout
    if (uiView->getScoreLabel() && uiView->getHighScoreLabel()) {
        layout->addWidget(uiView->getScoreLabel());
        layout->addWidget(uiView->getHighScoreLabel());
    }
    
    // Ajouter le label de sortie vidéo s'il existe
    if (uiView->getVideoOutputLabel()) {
        QLabel* videoLabel = uiView->getVideoOutputLabel();
        layout->addWidget(videoLabel);
        
        // Activer la visibilité du label et ajouter plus de débogage
        videoLabel->setVisible(true);
        qDebug() << "MainWindow: Label vidéo ajouté au dock - Taille:" 
                << videoLabel->width() << "x" << videoLabel->height() 
                << "- Visible:" << videoLabel->isVisible();
    } else {
        qDebug() << "ERREUR: Label vidéo non disponible dans UIView";
    }
    
    dockContent->setLayout(layout);
    videoDock->setWidget(dockContent);
    
    videoDock->setFeatures(QDockWidget::DockWidgetMovable | QDockWidget::DockWidgetFloatable);
    addDockWidget(Qt::TopDockWidgetArea, videoDock);
    
    // Définir le widget central comme étant le renderer OpenGL
    setCentralWidget(glRenderer);
    
    // Le jeu a déjà été initialisé plus haut, il suffit de le démarrer
    gameController->startGame();
    
    // Redimensionner la fenêtre principale
    resize(1200, 800);
    
    qDebug() << "MainWindow initialisée avec l'architecture MVC";
}

void MainWindow::updateScoreDisplay(int newScore, int highScore)
{
    // Mettre à jour l'affichage du score dans l'interface utilisateur
    uiView->updateScoreDisplay(newScore, highScore);
}

void MainWindow::resetGame()
{
    // Notifier l'interface utilisateur que le jeu a été réinitialisé
    uiView->showGameResetIndicator();
    
    // Pas besoin d'effets visuels supplémentaires car showGameResetIndicator s'en occupe déjà
}

MainWindow::~MainWindow()
{
    // Arrêter le jeu proprement
    if (gameController) {
        gameController->stopGame();
    }
    
    // Les modèles, vues et contrôleurs seront automatiquement supprimés 
    // car ils sont des enfants de MainWindow
    qDebug() << "MainWindow détruite proprement";
}

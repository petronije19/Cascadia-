#include "resultsWindow.h"


resultsWindow::resultsWindow(QWidget *parent)
    : QWidget(parent), m_table(new QTableWidget(this)), m_closeButton(new QPushButton("Close", this)) {

    QVBoxLayout *layout = new QVBoxLayout(this);
    m_table->setFixedSize(1190,300);
    layout->addWidget(m_table);
    layout->addWidget(m_closeButton);

    setLayout(layout);

    connect(m_closeButton, &QPushButton::clicked, this, &resultsWindow::close);
}

void resultsWindow::populateResults(const QVector<QPair<Player*, QVector<int>>> &results) {
    m_table->setRowCount(results.size());
    m_table->setColumnCount(results[0].second.size() + 4);
    m_table->setEditTriggers(QAbstractItemView::NoEditTriggers);
    m_table->setStyleSheet(
        "QTableWidget {"
        "    background-color: #fff5e6;" // Svetlo braon pozadina
        "    border: 1px solid #a67c52;"  // Tamniji okvir (braonasti)
        "    font-family: 'Arial', sans-serif;"
        "    font-size: 14px;"
        "    color: #4e4b31;"  // Tamno žuta boja teksta
        "}"
        "QTableWidget::item {"
        "    border: 1px solid #c8a865;"  // Svetlo zlatni okvir za stavke
        "    padding: 5px;"
        "    text-align: center;"
        "    background-color: #ffecb3;"  // Svetlo žuta pozadina stavki
        "}"
        "QTableWidget::item:selected {"
        "    background-color: #d4af37;"  // Zlatna pozadina za selektovane stavke
        "    color: white;"  // Tekst bela boja kada je selektovano
        "}"
        "QHeaderView::section {"
        "    background-color: #a67c52;"  // Braonasta pozadina za zaglavlja
        "    color: white;"  // Bela boja teksta u zaglavljima
        "    font-weight: bold;"
        "    padding: 10px;"
        "    text-align: center;"
        "}"
        "QPushButton {"
        "    background-color: #d4af37;"  // Zlatna boja dugmadi
        "    color: white;"
        "    font-size: 16px;"
        "    padding: 10px 20px;"
        "    border-radius: 5px;"
        "}"
        "QPushButton:hover {"
        "    background-color: #f1c232;"  // Svetlo zlatno dugme pri hoveru
        "}"
        // "QTableWidget::item:nth-child(13) {"
        // "    background-color: rgb(255, 0, 0);"  // Crvena boja za 13. kolonu
        // "    color: white;"  // Bela boja teksta
        "}"

    );

    QStringList headers;
    headers << "Player" << "bear" << "elk" << "fox" << "hawk" << "salmon" << "DESERT"
            << "FOREST"<<"LAKE"<<"MOUNTAIN"<<"SWAMP"<<"Strongest Habitat"<<"Pinecones"<<"TOTAL SCORE";

    m_table->setHorizontalHeaderLabels(headers);

    for (int i = 0; i < results.size(); ++i) {
        QTableWidgetItem *nameItem = new QTableWidgetItem(results[i].first->playerName());
        m_table->setItem(i, 0, nameItem);

        int totalScore=0;
        int maxHabitatScore=0;
        QString strongestHabitat;
        QString strongestHabitatWithScore;

        int pinecones=results[i].first->pineconeNumber();

        for (int j = 0; j < results[i].second.size(); ++j) {
            int animalScore = results[i].second[j];
            if(j<5){
                totalScore+=animalScore;
            }

            QTableWidgetItem *scoreItem = new QTableWidgetItem(QString::number(results[i].second[j]));
            m_table->setItem(i, j + 1, scoreItem);

            if (j >= 5) { // 5. do 9. indeks su okruženja
                if (animalScore > maxHabitatScore) {
                    maxHabitatScore = animalScore;

                    strongestHabitat = headers[j + 1]; // Ime okruženja u zaglavlju
                }
            }

        }
        totalScore+=maxHabitatScore;
        totalScore+=pinecones;

        // Dodajte naziv najjačeg habitata i njegov rezultat
        strongestHabitatWithScore = strongestHabitat + " - " + QString::number(maxHabitatScore);

        // Upisivanje najjačeg okruženja i ukupnog rezultata u poslednje dve kolone
        QTableWidgetItem *strongestEnvItem = new QTableWidgetItem(strongestHabitatWithScore);
        m_table->setItem(i, results[i].second.size() + 1, strongestEnvItem);

        // Dodajte broj pineconova
        QTableWidgetItem *pineconeItem = new QTableWidgetItem(QString::number(pinecones));  // Ovde treba postaviti stvarni broj pineconova
        m_table->setItem(i, results[i].second.size() + 2, pineconeItem);

        QTableWidgetItem *totalScoreItem = new QTableWidgetItem(QString::number(totalScore));
        m_table->setItem(i, results[i].second.size() + 3, totalScoreItem);

    }

    m_table->resizeColumnsToContents();
}

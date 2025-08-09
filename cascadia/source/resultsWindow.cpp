#include "resultsWindow.h"

#include <QHeaderView>
#include <QScrollBar>

resultsWindow::resultsWindow(QWidget *parent)
    : QWidget(parent), m_table(new QTableWidget(this)),
      m_closeButton(new QPushButton("Close", this)), m_winnerLabel(new QLabel("WINNER :"))
{
    this->setStyleSheet("QWidget { background-color: #b05e27; }");
    this->setWindowTitle("Game Results");

    QVBoxLayout *layout = new QVBoxLayout(this);
    m_table->setHorizontalScrollBarPolicy(Qt::ScrollBarAlwaysOff);
    layout->addWidget(m_table);
    layout->addWidget(m_winnerLabel, 0, Qt::AlignCenter);
    layout->addWidget(m_closeButton, 0, Qt::AlignCenter);
    setLayout(layout);

    connect(m_closeButton, &QPushButton::clicked, this, &resultsWindow::close);
}

resultsWindow::~resultsWindow() {}

void resultsWindow::populateResults(const QVector<QPair<Player *, QVector<int>>> &results)
{
    m_table->setRowCount(results.size());
    m_table->setColumnCount(results[0].second.size() + 4);
    m_table->setEditTriggers(QAbstractItemView::NoEditTriggers);
    m_table->setStyleSheet("QTableWidget {"
                           "    background-color: #b05e27;"
                           "    border: 2px solid #a67c52;"
                           "    font-family: 'Arial', sans-serif;"
                           "    font-size: 14px;"
                           "    color: #4e4b31;"
                           "}"
                           "QTableWidget::item {"
                           "    border: 1px solid #c8a865;"
                           "    padding: 5px;"
                           "    text-align: center;"
                           "    background-color: #ffecb3;"
                           "}"
                           "QTableWidget::item:selected {"
                           "    background-color: #d4af37;"
                           "    color: white;"
                           "}"
                           "QHeaderView::section {"
                           "    background-color: #a67c52;"
                           "    color: white;"
                           "    font-weight: bold;"
                           "    padding: 10px;"
                           "    text-align: center;"
                           "}"
                           "QPushButton {"
                           "    background-color: #d4af37;"
                           "    color: white;"
                           "    font-size: 16px;"
                           "    padding: 10px 20px;"
                           "    border-radius: 5px;"
                           "}"
                           "QPushButton:hover {"
                           "    background-color: #f1c232;"
                           "}");

    m_winnerLabel->setStyleSheet("QLabel {"
                                 "  font-weight: bold;"
                                 "  color: white; "
                                 "  background-color: #d4af37;"
                                 "  font-size: 16px;"
                                 "  padding: 10px 20px;"
                                 "  border-radius: 5px;"
                                 "}");

    m_closeButton->setStyleSheet("QPushButton {"
                                 "   background-color: #934e20;"
                                 "   border: 4px solid #333333;"
                                 "   color: white;"
                                 "   font-size: 16px;"
                                 "   font-weight: bold;"
                                 "   height: 30px;"
                                 "   width: 70px;"
                                 "}"
                                 "QPushButton:hover {"
                                 "   background-color: #bf7c3f;"
                                 "}");

    QStringList headers;
    headers << "Player" << "Bear" << "Elk" << "Fox" << "Hawk" << "Salmon" << "Desert" << "Forest"
            << "Lake" << "Mountain" << "Swamp" << "Strongest Habitat" << "Pinecones"
            << "TOTAL SCORE";

    m_table->setHorizontalHeaderLabels(headers);
    int maxPoints = 0;

    for (int i = 0; i < results.size(); ++i)
    {
        QTableWidgetItem *nameItem = new QTableWidgetItem(results[i].first->playerName());
        m_table->setItem(i, 0, nameItem);

        int     totalScore      = 0;
        int     maxHabitatScore = 0;
        QString strongestHabitat;
        QString strongestHabitatWithScore;

        int pinecones = results[i].first->pineconeNumber();

        for (int j = 0; j < results[i].second.size(); ++j)
        {
            int animalScore = results[i].second[j];
            totalScore += animalScore;

            QTableWidgetItem *scoreItem =
                new QTableWidgetItem(QString::number(results[i].second[j]));
            m_table->setItem(i, j + 1, scoreItem);

            if (j >= 5)
            { // 5. do 9. indeks su okruženja
                if (animalScore > maxHabitatScore)
                {
                    maxHabitatScore = animalScore;

                    strongestHabitat = headers[j + 1];
                }
            }
        }
        totalScore += pinecones;

        if (totalScore > maxPoints)
        {
            maxPoints = totalScore;
            m_winnerLabel->setText("WINNER: " + results[i].first->playerName());
        }

        strongestHabitatWithScore = strongestHabitat + " - " + QString::number(maxHabitatScore);

        QTableWidgetItem *strongestEnvItem = new QTableWidgetItem(strongestHabitatWithScore);
        m_table->setItem(i, results[i].second.size() + 1, strongestEnvItem);

        QTableWidgetItem *pineconeItem = new QTableWidgetItem(QString::number(pinecones));
        m_table->setItem(i, results[i].second.size() + 2, pineconeItem);

        QTableWidgetItem *totalScoreItem = new QTableWidgetItem(QString::number(totalScore));
        m_table->setItem(i, results[i].second.size() + 3, totalScoreItem);
    }

    m_table->resizeColumnsToContents();
    m_table->resizeRowsToContents();

    int tableWidth = m_table->horizontalHeader()->length() +
                     m_table->verticalScrollBar()->sizeHint().width() + 20;
    int tableHeight = m_table->verticalHeader()->length() +
                      m_table->horizontalScrollBar()->sizeHint().height() + 40;

    int extraHeight = m_closeButton->sizeHint().height() + layout()->spacing() * 2;
    int totalHeight = tableHeight + extraHeight + layout()->contentsMargins().top() +
                      layout()->contentsMargins().bottom();
    int totalWidth =
        tableWidth + layout()->contentsMargins().left() + layout()->contentsMargins().right();

    resize(totalWidth, totalHeight + 100);
}

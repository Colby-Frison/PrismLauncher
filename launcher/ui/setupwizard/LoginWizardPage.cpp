#include "LoginWizardPage.h"
#include "minecraft/auth/AccountList.h"
#include "ui_LoginWizardPage.h"

#include "AccountCoordinator.h"

LoginWizardPage::LoginWizardPage(AccountCoordinator* accountCoordinator, QWidget* parent)
    : BaseWizardPage(parent), m_accountCoordinator(accountCoordinator), ui(new Ui::LoginWizardPage)
{
    ui->setupUi(this);
}

LoginWizardPage::~LoginWizardPage()
{
    delete ui;
}

void LoginWizardPage::initializePage() {}

bool LoginWizardPage::validatePage()
{
    return true;
}

void LoginWizardPage::retranslate()
{
    ui->retranslateUi(this);
}

void LoginWizardPage::on_pushButton_clicked()
{
    wizard()->hide();
    const auto outcome = m_accountCoordinator ? m_accountCoordinator->addMicrosoftAccount(nullptr, true)
                                              : AccountCoordinator::AddOutcome::Rejected;
    wizard()->show();
    if (outcome != AccountCoordinator::AddOutcome::Rejected) {
        if (wizard()->currentId() == wizard()->pageIds().last()) {
            wizard()->accept();
        } else {
            wizard()->next();
        }
    }
}

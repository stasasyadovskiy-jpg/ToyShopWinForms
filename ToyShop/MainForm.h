// Forms/MainForm.h
#pragma once
#include <msclr/marshal_cppstd.h>
#include "UserManager.h"
#include "Warehouse.h"
#include "RegisterForm.h"
#include "BuyerForm.h"
#include "AdminForm.h"

namespace ToyShopWinForms {

    using namespace System;
    using namespace System::Windows::Forms;
    using namespace System::Drawing;

    public ref class MainForm : public Form {
    private:
        UserManager* userManager;
        Warehouse* warehouse;
        TextBox^ txtLogin;
        TextBox^ txtPassword;

        void InitializeComponent() {
            this->Text = L"ToyShop - Магазин детских игрушек";
            this->Size = Drawing::Size(450, 320);
            this->StartPosition = FormStartPosition::CenterScreen;
            this->BackColor = Color::White;
            this->FormBorderStyle = System::Windows::Forms::FormBorderStyle::FixedSingle;
            this->MaximizeBox = false;

            Label^ lblTitle = gcnew Label();
            lblTitle->Text = L"ДОБРО ПОЖАЛОВАТЬ В\nМАГАЗИН ДЕТСКИХ ИГРУШЕК";
            lblTitle->Font = gcnew System::Drawing::Font(L"Microsoft Sans Serif", 14, FontStyle::Bold);
            lblTitle->ForeColor = Color::DarkBlue;
            lblTitle->Size = Drawing::Size(400, 60);
            lblTitle->Location = Drawing::Point(20, 20);
            lblTitle->TextAlign = ContentAlignment::MiddleCenter;

            GroupBox^ groupBox = gcnew GroupBox();
            groupBox->Text = L"Вход в систему";
            groupBox->Size = Drawing::Size(380, 120);
            groupBox->Location = Drawing::Point(20, 100);
            groupBox->Font = gcnew System::Drawing::Font(L"Microsoft Sans Serif", 10);

            Label^ lblLogin = gcnew Label();
            lblLogin->Text = L"Логин:";
            lblLogin->Location = Drawing::Point(20, 30);
            lblLogin->Size = Drawing::Size(60, 25);

            txtLogin = gcnew TextBox();
            txtLogin->Location = Drawing::Point(90, 30);
            txtLogin->Size = Drawing::Size(260, 25);

            Label^ lblPassword = gcnew Label();
            lblPassword->Text = L"Пароль:";
            lblPassword->Location = Drawing::Point(20, 65);
            lblPassword->Size = Drawing::Size(60, 25);

            txtPassword = gcnew TextBox();
            txtPassword->Location = Drawing::Point(90, 65);
            txtPassword->Size = Drawing::Size(260, 25);
            txtPassword->PasswordChar = '*';

            groupBox->Controls->Add(lblLogin);
            groupBox->Controls->Add(txtLogin);
            groupBox->Controls->Add(lblPassword);
            groupBox->Controls->Add(txtPassword);

            Button^ btnLogin = gcnew Button();
            btnLogin->Text = L"ВОЙТИ";
            btnLogin->BackColor = Color::LightGreen;
            btnLogin->Size = Drawing::Size(100, 35);
            btnLogin->Location = Drawing::Point(20, 230);
            btnLogin->Click += gcnew EventHandler(this, &MainForm::OnLogin);

            Button^ btnRegister = gcnew Button();
            btnRegister->Text = L"РЕГИСТРАЦИЯ";
            btnRegister->Size = Drawing::Size(100, 35);
            btnRegister->Location = Drawing::Point(130, 230);
            btnRegister->Click += gcnew EventHandler(this, &MainForm::OnRegister);

            Button^ btnRegisterAdmin = gcnew Button();
            btnRegisterAdmin->Text = L"РЕГ. АДМИНА";
            btnRegisterAdmin->Size = Drawing::Size(100, 35);
            btnRegisterAdmin->Location = Drawing::Point(240, 230);
            btnRegisterAdmin->Click += gcnew EventHandler(this, &MainForm::OnRegisterAdmin);

            Button^ btnExit = gcnew Button();
            btnExit->Text = L"ВЫХОД";
            btnExit->BackColor = Color::LightCoral;
            btnExit->Size = Drawing::Size(100, 35);
            btnExit->Location = Drawing::Point(350, 230);
            btnExit->Click += gcnew EventHandler(this, &MainForm::OnExit);

            this->Controls->Add(lblTitle);
            this->Controls->Add(groupBox);
            this->Controls->Add(btnLogin);
            this->Controls->Add(btnRegister);
            this->Controls->Add(btnRegisterAdmin);
            this->Controls->Add(btnExit);
        }

    public:
        MainForm() {
            InitializeComponent();
            userManager = new UserManager();
            warehouse = new Warehouse();
            userManager->loadUsers();
            warehouse->loadToys();
        }

        ~MainForm() {
            delete userManager;
            delete warehouse;
        }

    private:
        void OnLogin(Object^ sender, EventArgs^ e) {
            using namespace msclr::interop;

            std::string login = marshal_as<std::string>(txtLogin->Text);
            std::string password = marshal_as<std::string>(txtPassword->Text);

            User* user = userManager->login(login, password);
            if (user) {
                if (user->getRole() == "buyer") {
                    BuyerForm^ buyerForm = gcnew BuyerForm(user, warehouse);
                    this->Hide();
                    buyerForm->ShowDialog();
                    this->Show();
                }
                else {
                    AdminForm^ adminForm = gcnew AdminForm(user, warehouse);
                    this->Hide();
                    adminForm->ShowDialog();
                    this->Show();
                }
                txtLogin->Clear();
                txtPassword->Clear();
            }
            else {
                MessageBox::Show(L"Неверный логин или пароль!", L"Ошибка",
                    MessageBoxButtons::OK, MessageBoxIcon::Error);
            }
        }

        void OnRegister(Object^ sender, EventArgs^ e) {
            RegisterForm^ regForm = gcnew RegisterForm(userManager, false);
            regForm->ShowDialog();
        }

        void OnRegisterAdmin(Object^ sender, EventArgs^ e) {
            if (userManager->isAdminExists()) {
                MessageBox::Show(L"Администратор уже зарегистрирован!", L"Ошибка",
                    MessageBoxButtons::OK, MessageBoxIcon::Error);
            }
            else {
                RegisterForm^ regForm = gcnew RegisterForm(userManager, true);
                regForm->ShowDialog();
            }
        }

        void OnExit(Object^ sender, EventArgs^ e) {
            userManager->saveUsers();
            warehouse->saveToys();
            Application::Exit();
        }
    };
}
// Forms/BuyerForm.h
#pragma once
#include <msclr/marshal_cppstd.h>
#include <algorithm>
#include <iomanip>
#include <sstream>
#include "Warehouse.h"
#include "Cart.h"
#include "User.h"
#include "CartForm.h"

namespace ToyShopWinForms {

    using namespace System;
    using namespace System::Windows::Forms;
    using namespace System::Drawing;

    public ref class BuyerForm : public Form {
    private:
        User* currentUser;
        Warehouse* warehouse;
        Cart* cart;
        DataGridView^ dgvCatalog;
        Label^ lblInfo;
        Button^ btnLogout;
        Button^ btnSortAsc;
        Button^ btnSortDesc;
        Button^ btnSortCategory;
        Button^ btnAddToCart;
        Button^ btnViewCart;
        NumericUpDown^ nudQuantity;

        String^ FormatPrice(double price) {
            std::stringstream ss;
            ss << std::fixed << std::setprecision(2) << price;
            return gcnew String(ss.str().c_str());
        }

        void UpdateCartInfo() {
            lblInfo->Text = L"Покупатель: " + gcnew String(currentUser->getLogin().c_str()) +
                L" | Корзина: " + cart->getItemsCount() + L" товаров | " +
                FormatPrice(cart->getTotal()) + L" руб.";
        }

        void InitializeComponent() {
            this->Text = L"ToyShop - Панель покупателя";
            this->Size = Drawing::Size(950, 600);
            this->StartPosition = FormStartPosition::CenterScreen;
            this->BackColor = Color::White;
            this->FormBorderStyle = System::Windows::Forms::FormBorderStyle::FixedSingle;

            // Заголовок
            Label^ lblTitle = gcnew Label();
            lblTitle->Text = L"КАТАЛОГ ТОВАРОВ";
            lblTitle->Font = gcnew System::Drawing::Font(L"Microsoft Sans Serif", 16, FontStyle::Bold);
            lblTitle->ForeColor = Color::DarkBlue;
            lblTitle->Size = Drawing::Size(900, 40);
            lblTitle->Location = Drawing::Point(20, 10);
            lblTitle->TextAlign = ContentAlignment::MiddleCenter;

            // Таблица товаров (как в AdminForm)
            dgvCatalog = gcnew DataGridView();
            dgvCatalog->Location = Drawing::Point(20, 60);
            dgvCatalog->Size = Drawing::Size(900, 380);
            dgvCatalog->ReadOnly = true;
            dgvCatalog->AllowUserToAddRows = false;
            dgvCatalog->SelectionMode = DataGridViewSelectionMode::FullRowSelect;
            dgvCatalog->AutoSizeColumnsMode = DataGridViewAutoSizeColumnsMode::Fill;
            dgvCatalog->BackgroundColor = Color::White;
            dgvCatalog->Font = gcnew System::Drawing::Font(L"Microsoft Sans Serif", 10);
            dgvCatalog->RowHeadersVisible = false;
            dgvCatalog->AllowUserToResizeColumns = false;
            dgvCatalog->AllowUserToResizeRows = false;
            dgvCatalog->ColumnHeadersHeightSizeMode = DataGridViewColumnHeadersHeightSizeMode::DisableResizing;
            dgvCatalog->ColumnHeadersHeight = 35;

            // Убираем выделение
            dgvCatalog->ClearSelection();
            dgvCatalog->CurrentCell = nullptr;

            // Вертикальные линии между столбцами
            dgvCatalog->CellBorderStyle = DataGridViewCellBorderStyle::Single;
            dgvCatalog->GridColor = Color::LightGray;

            // Настройка заголовков
            dgvCatalog->EnableHeadersVisualStyles = false;
            dgvCatalog->ColumnHeadersDefaultCellStyle->BackColor = Color::FromArgb(240, 240, 240);
            dgvCatalog->ColumnHeadersDefaultCellStyle->Font = gcnew System::Drawing::Font(L"Microsoft Sans Serif", 11, FontStyle::Bold);
            dgvCatalog->ColumnHeadersDefaultCellStyle->Alignment = DataGridViewContentAlignment::MiddleCenter;
            dgvCatalog->ColumnHeadersDefaultCellStyle->ForeColor = Color::DarkBlue;

            // Настройка ячеек
            dgvCatalog->DefaultCellStyle->Font = gcnew System::Drawing::Font(L"Microsoft Sans Serif", 10);
            dgvCatalog->DefaultCellStyle->Alignment = DataGridViewContentAlignment::MiddleLeft;
            dgvCatalog->RowTemplate->Height = 30;
            dgvCatalog->AlternatingRowsDefaultCellStyle->BackColor = Color::FromArgb(248, 248, 248);

            // Событие для сброса выделения
            this->Shown += gcnew EventHandler(this, &BuyerForm::OnFormShown);

            // Кнопки сортировки
            btnSortAsc = gcnew Button();
            btnSortAsc->Text = L"СОРТИРОВКА ПО ЦЕНЕ ↑";
            btnSortAsc->BackColor = Color::LightBlue;
            btnSortAsc->Size = Drawing::Size(180, 35);
            btnSortAsc->Location = Drawing::Point(20, 450);
            btnSortAsc->Font = gcnew System::Drawing::Font(L"Microsoft Sans Serif", 8, FontStyle::Bold);
            btnSortAsc->Click += gcnew EventHandler(this, &BuyerForm::OnSortAsc);

            btnSortDesc = gcnew Button();
            btnSortDesc->Text = L"СОРТИРОВКА ПО ЦЕНЕ ↓";
            btnSortDesc->BackColor = Color::LightBlue;
            btnSortDesc->Size = Drawing::Size(180, 35);
            btnSortDesc->Location = Drawing::Point(205, 450);
            btnSortDesc->Font = gcnew System::Drawing::Font(L"Microsoft Sans Serif", 8, FontStyle::Bold);
            btnSortDesc->Click += gcnew EventHandler(this, &BuyerForm::OnSortDesc);

            btnSortCategory = gcnew Button();
            btnSortCategory->Text = L"СОРТИРОВКА ПО КАТЕГОРИЯМ";
            btnSortCategory->BackColor = Color::LightYellow;
            btnSortCategory->Size = Drawing::Size(230, 35);
            btnSortCategory->Location = Drawing::Point(390, 450);
            btnSortCategory->Font = gcnew System::Drawing::Font(L"Microsoft Sans Serif", 9, FontStyle::Bold);
            btnSortCategory->Click += gcnew EventHandler(this, &BuyerForm::OnSortByCategory);

            // Добавление в корзину
            Label^ lblQuantity = gcnew Label();
            lblQuantity->Text = L"Количество:";
            lblQuantity->Location = Drawing::Point(620, 455);
            lblQuantity->Size = Drawing::Size(90, 25);
            lblQuantity->Font = gcnew System::Drawing::Font(L"Microsoft Sans Serif", 10);

            nudQuantity = gcnew NumericUpDown();
            nudQuantity->Minimum = 1;
            nudQuantity->Maximum = 100;
            nudQuantity->Value = 1;
            nudQuantity->Location = Drawing::Point(710, 453);
            nudQuantity->Size = Drawing::Size(55, 25);
            nudQuantity->Font = gcnew System::Drawing::Font(L"Microsoft Sans Serif", 10);

            btnAddToCart = gcnew Button();
            btnAddToCart->Text = L"ДОБАВИТЬ В КОРЗИНУ";
            btnAddToCart->BackColor = Color::LightGreen;
            btnAddToCart->Size = Drawing::Size(150, 35);
            btnAddToCart->Location = Drawing::Point(770, 450);
            btnAddToCart->Font = gcnew System::Drawing::Font(L"Microsoft Sans Serif", 8, FontStyle::Bold);
            btnAddToCart->Click += gcnew EventHandler(this, &BuyerForm::OnAddToCart);

            // Кнопка просмотра корзины
            btnViewCart = gcnew Button();
            btnViewCart->Text = L"КОРЗИНА";
            btnViewCart->BackColor = Color::LightBlue;
            btnViewCart->Size = Drawing::Size(120, 35);
            btnViewCart->Location = Drawing::Point(670, 500);
            btnViewCart->Font = gcnew System::Drawing::Font(L"Microsoft Sans Serif", 10, FontStyle::Bold);
            btnViewCart->Click += gcnew EventHandler(this, &BuyerForm::OnViewCart);

            // Информация о покупателе
            lblInfo = gcnew Label();
            lblInfo->Font = gcnew System::Drawing::Font(L"Microsoft Sans Serif", 11, FontStyle::Bold);
            lblInfo->ForeColor = Color::DarkBlue;
            lblInfo->Size = Drawing::Size(500, 30);
            lblInfo->Location = Drawing::Point(20, 500);
            lblInfo->TextAlign = ContentAlignment::MiddleLeft;

            // Кнопка выхода
            btnLogout = gcnew Button();
            btnLogout->Text = L"ВЫХОД";
            btnLogout->BackColor = Color::LightCoral;
            btnLogout->Size = Drawing::Size(120, 35);
            btnLogout->Location = Drawing::Point(800, 500);
            btnLogout->Font = gcnew System::Drawing::Font(L"Microsoft Sans Serif", 10, FontStyle::Bold);
            btnLogout->Click += gcnew EventHandler(this, &BuyerForm::OnLogout);

            // Добавляем все элементы
            this->Controls->Add(lblTitle);
            this->Controls->Add(dgvCatalog);
            this->Controls->Add(btnSortAsc);
            this->Controls->Add(btnSortDesc);
            this->Controls->Add(btnSortCategory);
            this->Controls->Add(lblQuantity);
            this->Controls->Add(nudQuantity);
            this->Controls->Add(btnAddToCart);
            this->Controls->Add(btnViewCart);
            this->Controls->Add(lblInfo);
            this->Controls->Add(btnLogout);

            LoadCatalog();
            UpdateCartInfo();
        }

    public:
        BuyerForm(User* user, Warehouse* w) {
            currentUser = user;
            warehouse = w;
            cart = new Cart(warehouse);
            InitializeComponent();
            this->Text += L": " + gcnew String(currentUser->getLogin().c_str());
        }

        ~BuyerForm() {
            delete cart;
        }

        void LoadCatalog() {
            dgvCatalog->Rows->Clear();
            dgvCatalog->Columns->Clear();

            // Колонки как в AdminForm
            dgvCatalog->Columns->Add(L"ID", L"ID");
            dgvCatalog->Columns->Add(L"Name", L"Название");
            dgvCatalog->Columns->Add(L"Category", L"Категория");
            dgvCatalog->Columns->Add(L"Price", L"Цена (руб.)");
            dgvCatalog->Columns->Add(L"Stock", L"На складе");

            // Настройка выравнивания заголовков
            for (int i = 0; i < dgvCatalog->Columns->Count; i++) {
                dgvCatalog->Columns[i]->HeaderCell->Style->Alignment = DataGridViewContentAlignment::MiddleCenter;
            }

            // Настройка выравнивания ячеек
            dgvCatalog->Columns[0]->DefaultCellStyle->Alignment = DataGridViewContentAlignment::MiddleCenter;  // ID по центру
            dgvCatalog->Columns[3]->DefaultCellStyle->Alignment = DataGridViewContentAlignment::MiddleRight;   // Цена по правому краю
            dgvCatalog->Columns[4]->DefaultCellStyle->Alignment = DataGridViewContentAlignment::MiddleCenter;  // Количество по центру

            auto toys = warehouse->getAllToys();
            for (const auto& toy : toys) {
                dgvCatalog->Rows->Add(
                    gcnew String(std::to_string(toy.getId()).c_str()),
                    gcnew String(toy.getName().c_str()),
                    gcnew String(toy.getCategory().c_str()),
                    FormatPrice(toy.getPrice()),
                    gcnew String(std::to_string(toy.getQuantity()).c_str())
                );
            }

            // Убираем выделение
            dgvCatalog->ClearSelection();
            dgvCatalog->CurrentCell = nullptr;
        }

        void OnFormShown(Object^ sender, EventArgs^ e) {
            dgvCatalog->ClearSelection();
            dgvCatalog->CurrentCell = nullptr;
        }

        void DisplayToys(const std::vector<Toy>& toys) {
            dgvCatalog->Rows->Clear();
            for (const auto& toy : toys) {
                dgvCatalog->Rows->Add(
                    gcnew String(std::to_string(toy.getId()).c_str()),
                    gcnew String(toy.getName().c_str()),
                    gcnew String(toy.getCategory().c_str()),
                    FormatPrice(toy.getPrice()),
                    gcnew String(std::to_string(toy.getQuantity()).c_str())
                );
            }
            dgvCatalog->ClearSelection();
            dgvCatalog->CurrentCell = nullptr;
        }

        void OnAddToCart(Object^ sender, EventArgs^ e) {
            if (dgvCatalog->SelectedRows->Count == 0) {
                MessageBox::Show(L"Выберите товар!", L"Предупреждение");
                return;
            }

            int id = Convert::ToInt32(dgvCatalog->SelectedRows[0]->Cells[0]->Value);
            int quantity = (int)nudQuantity->Value;
            std::string name = msclr::interop::marshal_as<std::string>(
                dgvCatalog->SelectedRows[0]->Cells[1]->Value->ToString());

            // Преобразуем цену (заменяем точку на запятую для Convert)
            String^ priceStr = dgvCatalog->SelectedRows[0]->Cells[3]->Value->ToString();
            priceStr = priceStr->Replace(L".", L",");
            double price = Convert::ToDouble(priceStr);

            if (cart->addItem(id, name, price, quantity)) {
                MessageBox::Show(L"Товар добавлен в корзину!", L"Успех");
                LoadCatalog();
                UpdateCartInfo();
            }
            else {
                MessageBox::Show(L"Недостаточно товара на складе!", L"Ошибка");
            }
        }

        void OnViewCart(Object^ sender, EventArgs^ e) {
            CartForm^ cartForm = gcnew CartForm(cart, currentUser, warehouse);
            cartForm->ShowDialog();
            LoadCatalog();
            UpdateCartInfo();
        }

        void OnSortAsc(Object^ sender, EventArgs^ e) {
            auto toys = warehouse->getAllToys();
            for (size_t i = 0; i < toys.size() - 1; i++) {
                for (size_t j = 0; j < toys.size() - i - 1; j++) {
                    if (toys[j].getPrice() > toys[j + 1].getPrice()) {
                        Toy temp = toys[j];
                        toys[j] = toys[j + 1];
                        toys[j + 1] = temp;
                    }
                }
            }
            DisplayToys(toys);
            MessageBox::Show(L"Отсортировано по возрастанию цены!", L"Сортировка");
        }

        void OnSortDesc(Object^ sender, EventArgs^ e) {
            auto toys = warehouse->getAllToys();
            for (size_t i = 0; i < toys.size() - 1; i++) {
                for (size_t j = 0; j < toys.size() - i - 1; j++) {
                    if (toys[j].getPrice() < toys[j + 1].getPrice()) {
                        Toy temp = toys[j];
                        toys[j] = toys[j + 1];
                        toys[j + 1] = temp;
                    }
                }
            }
            DisplayToys(toys);
            MessageBox::Show(L"Отсортировано по убыванию цены!", L"Сортировка");
        }

        void OnSortByCategory(Object^ sender, EventArgs^ e) {
            auto toys = warehouse->getAllToys();
            for (size_t i = 0; i < toys.size() - 1; i++) {
                for (size_t j = 0; j < toys.size() - i - 1; j++) {
                    if (toys[j].getCategory() > toys[j + 1].getCategory()) {
                        Toy temp = toys[j];
                        toys[j] = toys[j + 1];
                        toys[j + 1] = temp;
                    }
                }
            }
            DisplayToys(toys);
            MessageBox::Show(L"Отсортировано по категориям!", L"Сортировка");
        }

        void OnLogout(Object^ sender, EventArgs^ e) {
            if (!cart->isEmpty()) {
                System::Windows::Forms::DialogResult result = MessageBox::Show(
                    L"Корзина не пуста. Вернуть товары на склад?",
                    L"Подтверждение",
                    MessageBoxButtons::YesNo,
                    MessageBoxIcon::Question);
                if (result == System::Windows::Forms::DialogResult::Yes) {
                    cart->clear();
                }
            }
            this->Close();
        }
    };
}
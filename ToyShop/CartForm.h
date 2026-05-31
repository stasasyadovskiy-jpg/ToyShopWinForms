// Forms/CartForm.h
#pragma once
#include <msclr/marshal_cppstd.h>
#include <iomanip>
#include <sstream>
#include <ctime>
#include <fstream>
#include "Cart.h"
#include "User.h"
#include "Warehouse.h"

namespace ToyShopWinForms {

    using namespace System;
    using namespace System::Windows::Forms;
    using namespace System::Drawing;

    public ref class CartForm : public Form {
    private:
        Cart* cart;
        User* currentUser;
        Warehouse* warehouse;
        DataGridView^ dgvCart;
        Label^ lblTotal;
        NumericUpDown^ nudQuantity;
        Button^ btnRemove;
        Button^ btnUpdate;
        Button^ btnClearCart;
        Button^ btnCheckout;
        Button^ btnClose;

        String^ FormatPrice(double price) {
            std::stringstream ss;
            ss << std::fixed << std::setprecision(2) << price;
            return gcnew String(ss.str().c_str());
        }

        void SaveReceiptToFile(const std::string& receipt, int orderNumber) {
            std::string filename = "receipt_" + std::to_string(orderNumber) + ".txt";
            std::ofstream file(filename);
            if (file.is_open()) {
                file << receipt;
                file.close();
            }
        }

        void InitializeComponent() {
            this->Text = L"МОЯ КОРЗИНА";
            this->Size = Drawing::Size(850, 550);
            this->StartPosition = FormStartPosition::CenterParent;
            this->BackColor = Color::White;
            this->FormBorderStyle = System::Windows::Forms::FormBorderStyle::FixedSingle;

            // Таблица корзины (как в AdminForm/BuyerForm)
            dgvCart = gcnew DataGridView();
            dgvCart->Location = Drawing::Point(15, 15);
            dgvCart->Size = Drawing::Size(800, 350);
            dgvCart->ReadOnly = true;
            dgvCart->AllowUserToAddRows = false;
            dgvCart->SelectionMode = DataGridViewSelectionMode::FullRowSelect;
            dgvCart->AutoSizeColumnsMode = DataGridViewAutoSizeColumnsMode::Fill;
            dgvCart->BackgroundColor = Color::White;
            dgvCart->Font = gcnew System::Drawing::Font(L"Microsoft Sans Serif", 10);
            dgvCart->RowHeadersVisible = false;
            dgvCart->AllowUserToResizeColumns = false;
            dgvCart->AllowUserToResizeRows = false;
            dgvCart->ColumnHeadersHeightSizeMode = DataGridViewColumnHeadersHeightSizeMode::DisableResizing;
            dgvCart->ColumnHeadersHeight = 35;

            // Убираем выделение
            dgvCart->ClearSelection();
            dgvCart->CurrentCell = nullptr;

            // Вертикальные линии между столбцами
            dgvCart->CellBorderStyle = DataGridViewCellBorderStyle::Single;
            dgvCart->GridColor = Color::LightGray;

            // Настройка заголовков
            dgvCart->EnableHeadersVisualStyles = false;
            dgvCart->ColumnHeadersDefaultCellStyle->BackColor = Color::FromArgb(240, 240, 240);
            dgvCart->ColumnHeadersDefaultCellStyle->Font = gcnew System::Drawing::Font(L"Microsoft Sans Serif", 11, FontStyle::Bold);
            dgvCart->ColumnHeadersDefaultCellStyle->Alignment = DataGridViewContentAlignment::MiddleCenter;
            dgvCart->ColumnHeadersDefaultCellStyle->ForeColor = Color::DarkBlue;

            // Настройка ячеек
            dgvCart->DefaultCellStyle->Font = gcnew System::Drawing::Font(L"Microsoft Sans Serif", 10);
            dgvCart->DefaultCellStyle->Alignment = DataGridViewContentAlignment::MiddleLeft;
            dgvCart->RowTemplate->Height = 30;
            dgvCart->AlternatingRowsDefaultCellStyle->BackColor = Color::FromArgb(248, 248, 248);

            // Событие для сброса выделения
            this->Shown += gcnew EventHandler(this, &CartForm::OnFormShown);

            // Итоговая сумма
            lblTotal = gcnew Label();
            lblTotal->Font = gcnew System::Drawing::Font(L"Microsoft Sans Serif", 14, FontStyle::Bold);
            lblTotal->ForeColor = Color::Black;
            lblTotal->Size = Drawing::Size(315, 35);
            lblTotal->Location = Drawing::Point(15, 380);
            lblTotal->TextAlign = ContentAlignment::MiddleLeft;

            // Разделительная линия
            Label^ lblLine = gcnew Label();
            lblLine->Text = L"────────────────────────────────────────────────────────────────────────────────";
            lblLine->ForeColor = Color::Gray;
            lblLine->Location = Drawing::Point(15, 425);
            lblLine->Size = Drawing::Size(800, 20);

            // Метка "Новое количество:"
            Label^ lblNewQty = gcnew Label();
            lblNewQty->Text = L"Новое количество:";
            lblNewQty->Font = gcnew System::Drawing::Font(L"Microsoft Sans Serif", 10);
            lblNewQty->Location = Drawing::Point(15, 455);
            lblNewQty->Size = Drawing::Size(140, 25);

            // Поле для количества
            nudQuantity = gcnew NumericUpDown();
            nudQuantity->Minimum = 1;
            nudQuantity->Maximum = 999;
            nudQuantity->Value = 1;
            nudQuantity->Location = Drawing::Point(155, 453);
            nudQuantity->Size = Drawing::Size(70, 35);
            nudQuantity->Font = gcnew System::Drawing::Font(L"Microsoft Sans Serif", 10);

            // Кнопка "ИЗМЕНИТЬ"
            btnUpdate = gcnew Button();
            btnUpdate->Text = L"ИЗМЕНИТЬ";
            btnUpdate->BackColor = Color::LightBlue;
            btnUpdate->Size = Drawing::Size(110, 35);
            btnUpdate->Location = Drawing::Point(240, 450);
            btnUpdate->Font = gcnew System::Drawing::Font(L"Microsoft Sans Serif", 10, FontStyle::Bold);
            btnUpdate->Click += gcnew EventHandler(this, &CartForm::OnUpdate);

            // Кнопка "УДАЛИТЬ"
            btnRemove = gcnew Button();
            btnRemove->Text = L"УДАЛИТЬ";
            btnRemove->BackColor = Color::LightCoral;
            btnRemove->Size = Drawing::Size(110, 35);
            btnRemove->Location = Drawing::Point(360, 450);
            btnRemove->Font = gcnew System::Drawing::Font(L"Microsoft Sans Serif", 10, FontStyle::Bold);
            btnRemove->Click += gcnew EventHandler(this, &CartForm::OnRemove);

            // Кнопка "ОЧИСТИТЬ КОРЗИНУ"
            btnClearCart = gcnew Button();
            btnClearCart->Text = L"ОЧИСТИТЬ КОРЗИНУ";
            btnClearCart->BackColor = Color::Orange;
            btnClearCart->Size = Drawing::Size(120, 35);
            btnClearCart->Location = Drawing::Point(480, 450);
            btnClearCart->Font = gcnew System::Drawing::Font(L"Microsoft Sans Serif", 8, FontStyle::Bold);
            btnClearCart->Click += gcnew EventHandler(this, &CartForm::OnClearCart);

            // Кнопка "ЗАКРЫТЬ"
            btnClose = gcnew Button();
            btnClose->Text = L"ЗАКРЫТЬ";
            btnClose->BackColor = Color::LightGray;
            btnClose->Size = Drawing::Size(110, 35);
            btnClose->Location = Drawing::Point(610, 450);
            btnClose->Font = gcnew System::Drawing::Font(L"Microsoft Sans Serif", 10, FontStyle::Bold);
            btnClose->Click += gcnew EventHandler(this, &CartForm::OnClose);

            // Кнопка "ОФОРМИТЬ ЗАКАЗ"
            btnCheckout = gcnew Button();
            btnCheckout->Text = L"ОФОРМИТЬ ЗАКАЗ";
            btnCheckout->BackColor = Color::LightGreen;
            btnCheckout->Size = Drawing::Size(180, 40);
            btnCheckout->Location = Drawing::Point(330, 378);
            btnCheckout->Font = gcnew System::Drawing::Font(L"Microsoft Sans Serif", 11, FontStyle::Bold);
            btnCheckout->Click += gcnew EventHandler(this, &CartForm::OnCheckout);

            this->Controls->Add(dgvCart);
            this->Controls->Add(lblTotal);
            this->Controls->Add(lblLine);
            this->Controls->Add(lblNewQty);
            this->Controls->Add(nudQuantity);
            this->Controls->Add(btnUpdate);
            this->Controls->Add(btnRemove);
            this->Controls->Add(btnClearCart);
            this->Controls->Add(btnClose);
            this->Controls->Add(btnCheckout);
        }

    public:
        CartForm(Cart* c, User* user, Warehouse* w) {
            cart = c;
            currentUser = user;
            warehouse = w;
            InitializeComponent();
            RefreshCart();
        }

        void RefreshCart() {
            dgvCart->Rows->Clear();
            dgvCart->Columns->Clear();

            // Колонки как в AdminForm/BuyerForm
            dgvCart->Columns->Add(L"ID", L"ID");
            dgvCart->Columns->Add(L"Name", L"Название");
            dgvCart->Columns->Add(L"Price", L"Цена (руб.)");
            dgvCart->Columns->Add(L"Quantity", L"Количество");
            dgvCart->Columns->Add(L"Total", L"Сумма (руб.)");

            // Настройка выравнивания заголовков
            for (int i = 0; i < dgvCart->Columns->Count; i++) {
                dgvCart->Columns[i]->HeaderCell->Style->Alignment = DataGridViewContentAlignment::MiddleCenter;
            }

            // Настройка выравнивания ячеек
            dgvCart->Columns[0]->DefaultCellStyle->Alignment = DataGridViewContentAlignment::MiddleCenter;  // ID по центру
            dgvCart->Columns[2]->DefaultCellStyle->Alignment = DataGridViewContentAlignment::MiddleRight;   // Цена по правому краю
            dgvCart->Columns[3]->DefaultCellStyle->Alignment = DataGridViewContentAlignment::MiddleCenter;  // Количество по центру
            dgvCart->Columns[4]->DefaultCellStyle->Alignment = DataGridViewContentAlignment::MiddleRight;   // Сумма по правому краю

            double total = 0;
            for (const auto& item : cart->getItems()) {
                double sum = item.price * item.quantity;
                total += sum;
                dgvCart->Rows->Add(
                    gcnew String(std::to_string(item.id).c_str()),
                    gcnew String(item.name.c_str()),
                    FormatPrice(item.price),
                    gcnew String(std::to_string(item.quantity).c_str()),
                    FormatPrice(sum)
                );
            }

            lblTotal->Text = L"ИТОГО К ОПЛАТЕ: " + FormatPrice(total) + L" руб.";

            // Убираем выделение
            dgvCart->ClearSelection();
            dgvCart->CurrentCell = nullptr;
        }

        void OnFormShown(Object^ sender, EventArgs^ e) {
            dgvCart->ClearSelection();
            dgvCart->CurrentCell = nullptr;
        }

        void OnRemove(Object^ sender, EventArgs^ e) {
            if (dgvCart->SelectedRows->Count > 0) {
                int id = Convert::ToInt32(dgvCart->SelectedRows[0]->Cells[0]->Value);
                cart->removeItem(id);
                RefreshCart();
            }
            else {
                MessageBox::Show(L"Выберите товар для удаления!", L"Предупреждение");
            }
        }

        void OnUpdate(Object^ sender, EventArgs^ e) {
            if (dgvCart->SelectedRows->Count > 0) {
                int id = Convert::ToInt32(dgvCart->SelectedRows[0]->Cells[0]->Value);
                int newQty = (int)nudQuantity->Value;
                if (cart->updateQuantity(id, newQty)) {
                    RefreshCart();
                }
                else {
                    MessageBox::Show(L"Недостаточно товара на складе!", L"Ошибка");
                }
            }
            else {
                MessageBox::Show(L"Выберите товар для изменения!", L"Предупреждение");
            }
        }

        void OnClearCart(Object^ sender, EventArgs^ e) {
            if (cart->isEmpty()) {
                MessageBox::Show(L"Корзина уже пуста!", L"Информация");
                return;
            }

            System::Windows::Forms::DialogResult result = MessageBox::Show(
                L"Вы уверены, что хотите очистить корзину?\nТовары будут возвращены на склад.",
                L"Подтверждение",
                MessageBoxButtons::YesNo,
                MessageBoxIcon::Question);

            if (result == System::Windows::Forms::DialogResult::Yes) {
                cart->clear();
                RefreshCart();
                MessageBox::Show(L"Корзина очищена!", L"Успех");
            }
        }

        void OnCheckout(Object^ sender, EventArgs^ e) {
            if (!cart->isEmpty()) {
                int orderNumber = cart->getNextOrderNumber();

                std::string receipt = cart->generateReceipt(
                    currentUser->getFullName(),
                    currentUser->getLogin(),
                    orderNumber
                );

                SaveReceiptToFile(receipt, orderNumber);

                MessageBox::Show(L"Чек сохранён в файл: receipt_" +
                    gcnew String(std::to_string(orderNumber).c_str()) + L".txt\n\nСпасибо за покупку!",
                    L"Заказ оформлен", MessageBoxButtons::OK, MessageBoxIcon::Information);

                cart->checkout();
                RefreshCart();
                this->Close();
            }
            else {
                MessageBox::Show(L"Корзина пуста!", L"Предупреждение");
            }
        }

        void OnClose(Object^ sender, EventArgs^ e) {
            this->Close();
        }
    };
}
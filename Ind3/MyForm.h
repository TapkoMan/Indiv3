#pragma once

namespace SynonymReplacer {

    using namespace System;
    using namespace System::Windows::Forms;
    using namespace System::Drawing;
    using namespace System::Text;
    using namespace System::Collections::Generic;

    public ref class MyForm : public System::Windows::Forms::Form
    {
    public:
        MyForm(void)
        {
            InitializeComponent();
        }

    protected:
        ~MyForm()
        {
            if (components)
            {
                delete components;
            }
        }

    private:
        System::Windows::Forms::TextBox^ textBoxInput;
        System::Windows::Forms::TextBox^ textBoxSynonyms;
        System::Windows::Forms::TextBox^ textBoxOutput;
        System::Windows::Forms::Button^ buttonReplace;
        System::Windows::Forms::Label^ labelInput;
        System::Windows::Forms::Label^ labelSynonyms;
        System::Windows::Forms::Label^ labelOutput;
        System::Windows::Forms::Button^ buttonExample;
        System::ComponentModel::Container^ components;

#pragma region Windows Form Designer generated code
        void InitializeComponent(void)
        {
            this->textBoxInput = (gcnew System::Windows::Forms::TextBox());
            this->textBoxSynonyms = (gcnew System::Windows::Forms::TextBox());
            this->textBoxOutput = (gcnew System::Windows::Forms::TextBox());
            this->buttonReplace = (gcnew System::Windows::Forms::Button());
            this->labelInput = (gcnew System::Windows::Forms::Label());
            this->labelSynonyms = (gcnew System::Windows::Forms::Label());
            this->labelOutput = (gcnew System::Windows::Forms::Label());
            this->buttonExample = (gcnew System::Windows::Forms::Button());
            this->SuspendLayout();
            // 
            // textBoxInput
            // 
            this->textBoxInput->Location = System::Drawing::Point(22, 52);
            this->textBoxInput->Multiline = true;
            this->textBoxInput->Name = L"textBoxInput";
            this->textBoxInput->ScrollBars = System::Windows::Forms::ScrollBars::Vertical;
            this->textBoxInput->Size = System::Drawing::Size(556, 95);
            this->textBoxInput->TabIndex = 0;
            // 
            // textBoxSynonyms
            // 
            this->textBoxSynonyms->Location = System::Drawing::Point(22, 186);
            this->textBoxSynonyms->Multiline = true;
            this->textBoxSynonyms->Name = L"textBoxSynonyms";
            this->textBoxSynonyms->ScrollBars = System::Windows::Forms::ScrollBars::Vertical;
            this->textBoxSynonyms->Size = System::Drawing::Size(556, 70);
            this->textBoxSynonyms->TabIndex = 1;
            // 
            // textBoxOutput
            // 
            this->textBoxOutput->Location = System::Drawing::Point(22, 333);
            this->textBoxOutput->Multiline = true;
            this->textBoxOutput->Name = L"textBoxOutput";
            this->textBoxOutput->ReadOnly = true;
            this->textBoxOutput->ScrollBars = System::Windows::Forms::ScrollBars::Vertical;
            this->textBoxOutput->Size = System::Drawing::Size(556, 84);
            this->textBoxOutput->TabIndex = 2;
            // 
            // buttonReplace
            // 
            this->buttonReplace->Location = System::Drawing::Point(22, 271);
            this->buttonReplace->Name = L"buttonReplace";
            this->buttonReplace->Size = System::Drawing::Size(150, 30);
            this->buttonReplace->TabIndex = 3;
            this->buttonReplace->Text = L"Заменить синонимы";
            this->buttonReplace->UseVisualStyleBackColor = true;
            this->buttonReplace->Click += gcnew System::EventHandler(this, &MyForm::buttonReplace_Click);
            // 
            // labelInput
            // 
            this->labelInput->AutoSize = true;
            this->labelInput->Location = System::Drawing::Point(22, 27);
            this->labelInput->Name = L"labelInput";
            this->labelInput->Size = System::Drawing::Size(110, 13);
            this->labelInput->TabIndex = 4;
            this->labelInput->Text = L"Исходный текст (f1):";
            // 
            // labelSynonyms
            // 
            this->labelSynonyms->AutoSize = true;
            this->labelSynonyms->Location = System::Drawing::Point(22, 164);
            this->labelSynonyms->Name = L"labelSynonyms";
            this->labelSynonyms->Size = System::Drawing::Size(192, 13);
            this->labelSynonyms->TabIndex = 5;
            this->labelSynonyms->Text = L"Пары синонимов через запятую (f2):";
            // 
            // labelOutput
            // 
            this->labelOutput->AutoSize = true;
            this->labelOutput->Location = System::Drawing::Point(19, 317);
            this->labelOutput->Name = L"labelOutput";
            this->labelOutput->Size = System::Drawing::Size(105, 13);
            this->labelOutput->TabIndex = 6;
            this->labelOutput->Text = L"Результат замены:";
            // 
            // buttonExample
            // 
            this->buttonExample->Location = System::Drawing::Point(200, 271);
            this->buttonExample->Name = L"buttonExample";
            this->buttonExample->Size = System::Drawing::Size(120, 30);
            this->buttonExample->TabIndex = 7;
            this->buttonExample->Text = L"Пример";
            this->buttonExample->UseVisualStyleBackColor = true;
            this->buttonExample->Click += gcnew System::EventHandler(this, &MyForm::buttonExample_Click);
            // 
            // MyForm
            // 
            this->AutoScaleDimensions = System::Drawing::SizeF(6, 13);
            this->AutoScaleMode = System::Windows::Forms::AutoScaleMode::Font;
            this->ClientSize = System::Drawing::Size(600, 439);
            this->Controls->Add(this->buttonExample);
            this->Controls->Add(this->labelOutput);
            this->Controls->Add(this->labelSynonyms);
            this->Controls->Add(this->labelInput);
            this->Controls->Add(this->buttonReplace);
            this->Controls->Add(this->textBoxOutput);
            this->Controls->Add(this->textBoxSynonyms);
            this->Controls->Add(this->textBoxInput);
            this->Name = L"MyForm";
            this->Text = L"Замена синонимов";
            this->ResumeLayout(false);
            this->PerformLayout();

        }
#pragma endregion

    private:


        Dictionary<String^, String^>^ ParseSynonyms(String^ f2)
        {
            Dictionary<String^, String^>^ synonyms = gcnew Dictionary<String^, String^>();

            if (String::IsNullOrWhiteSpace(f2))
                return synonyms;


            array<String^>^ words = f2->Split(',');


            for (int i = 0; i < words->Length - 1; i += 2)
            {
                String^ word = words[i]->Trim()->ToLower();
                String^ synonym = words[i + 1]->Trim()->ToLower();

                if (!String::IsNullOrWhiteSpace(word) && !String::IsNullOrWhiteSpace(synonym))
                {

                    if (!synonyms->ContainsKey(word))
                        synonyms->Add(word, synonym);
                    if (!synonyms->ContainsKey(synonym))
                        synonyms->Add(synonym, word);
                }
            }

            return synonyms;
        }


        String^ ReplaceSynonyms(String^ f1, String^ f2)
        {
            Dictionary<String^, String^>^ synonyms = ParseSynonyms(f2);

            if (synonyms->Count == 0)
                return f1;


            StringBuilder^ result = gcnew StringBuilder();
            StringBuilder^ currentWord = gcnew StringBuilder();

            for (int i = 0; i < f1->Length; i++)
            {
                Char c = f1[i];


                if (Char::IsLetter(c))
                {
                    currentWord->Append(c);
                }
                else
                {

                    if (currentWord->Length > 0)
                    {
                        String^ word = currentWord->ToString();
                        String^ wordLower = word->ToLower();

                        // Проверяем, есть ли синоним
                        if (synonyms->ContainsKey(wordLower))
                        {
                            String^ replacement = synonyms[wordLower];

                            if (Char::IsUpper(word[0]))
                            {
                                result->Append(Char::ToUpper(replacement[0]));
                                result->Append(replacement->Substring(1));
                            }
                            else
                            {
                                result->Append(replacement);
                            }
                        }
                        else
                        {
                            result->Append(word);
                        }

                        currentWord->Clear();
                    }

      
                    result->Append(c);
                }
            }

            // Обрабатываем последнее слово, если оно есть
            if (currentWord->Length > 0)
            {
                String^ word = currentWord->ToString();
                String^ wordLower = word->ToLower();

                if (synonyms->ContainsKey(wordLower))
                {
                    String^ replacement = synonyms[wordLower];
                    if (Char::IsUpper(word[0]))
                    {
                        result->Append(Char::ToUpper(replacement[0]));
                        result->Append(replacement->Substring(1));
                    }
                    else
                    {
                        result->Append(replacement);
                    }
                }
                else
                {
                    result->Append(word);
                }
            }

            return result->ToString();
        }

        System::Void buttonReplace_Click(System::Object^ sender, System::EventArgs^ e)
        {
            String^ f1 = textBoxInput->Text;
            String^ f2 = textBoxSynonyms->Text;

            if (String::IsNullOrWhiteSpace(f1))
            {
                MessageBox::Show("Введите исходный текст (f1)!", "Ошибка",
                    MessageBoxButtons::OK, MessageBoxIcon::Warning);
                return;
            }

            if (String::IsNullOrWhiteSpace(f2))
            {
                MessageBox::Show("Введите пары синонимов (f2)!", "Ошибка",
                    MessageBoxButtons::OK, MessageBoxIcon::Warning);
                return;
            }

       
            String^ result = ReplaceSynonyms(f1, f2);
            textBoxOutput->Text = result;
        }

        System::Void buttonExample_Click(System::Object^ sender, System::EventArgs^ e)
        {
            textBoxInput->Text = L"Быстрый автомобиль мчался по широкой дороге. "
                L"Маленький котенок играл с большим клубком. "
                L"Хороший друг всегда поможет в трудную минуту.";;

            textBoxSynonyms->Text = L"быстрый,скорый,"
                L"маленький,крошечный,"
                L"хороший,замечательный,"
                L"друг,товарищ,поможет,выручит";

            textBoxOutput->Text = L"";
        }
    };
}
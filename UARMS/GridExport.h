#pragma once
/*
 * GridExport.h
 * Saves whatever a DataGridView is showing to a CSV file that opens in Excel.
 * Used by the report forms (transcript, graduating list, ...).
 */

namespace UARMS {

	using namespace System;
	using namespace System::IO;
	using namespace System::Text;
	using namespace System::Windows::Forms;

	public ref class GridExport abstract sealed
	{
	public:
		static void ToCsv(DataGridView^ grid, String^ suggestedName) {
			SaveFileDialog^ dlg = gcnew SaveFileDialog();
			dlg->Filter = "CSV file (*.csv)|*.csv";
			dlg->FileName = suggestedName;
			if (dlg->ShowDialog() != DialogResult::OK)
				return;

			StringBuilder^ sb = gcnew StringBuilder();
			bool first = true;
			for each (DataGridViewColumn ^ col in grid->Columns) {
				if (!col->Visible) continue;
				if (!first) sb->Append(",");
				sb->Append(Quote(col->HeaderText));
				first = false;
			}
			sb->AppendLine();

			for each (DataGridViewRow ^ row in grid->Rows) {
				if (row->IsNewRow) continue;
				first = true;
				for each (DataGridViewColumn ^ col in grid->Columns) {
					if (!col->Visible) continue;
					if (!first) sb->Append(",");
					Object^ value = row->Cells[col->Index]->Value;
					sb->Append(Quote(value == nullptr ? "" : value->ToString()));
					first = false;
				}
				sb->AppendLine();
			}

			try {
				File::WriteAllText(dlg->FileName, sb->ToString(), Encoding::UTF8);
				MessageBox::Show("Saved to " + dlg->FileName, "Export", MessageBoxButtons::OK, MessageBoxIcon::Information);
			}
			catch (IOException^ ex) {
				MessageBox::Show("Could not save the file (is it open in Excel?)\n\n" + ex->Message, "Export",
					MessageBoxButtons::OK, MessageBoxIcon::Warning);
			}
		}

	private:
		static String^ Quote(String^ value) {
			if (value->IndexOfAny(gcnew array<wchar_t>{ ',', '"', '\n' }) < 0)
				return value;
			return "\"" + value->Replace("\"", "\"\"") + "\"";
		}
	};
}

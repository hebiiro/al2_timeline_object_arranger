#pragma once

namespace apn::arranger
{
	//
	// このクラスはメインウィンドウです。
	//
	inline struct main_window_t : my::layout::Window<config_dialog_base_t>
	{
		//
		// コンフィグでコントロールを更新します。
		//
		virtual BOOL on_to_ui() override
		{
			MY_TRACE_FUNC("");

			constexpr auto format = _T("{/g}");

			set_check(idc_flag_use_cursor_frame, hive.flag_use_cursor_frame);
			set_float(idc_time_shift_sec, hive.elements[hive.c_index.c_shift].sec, format);
			set_float(idc_time_align_sec, hive.elements[hive.c_index.c_align].sec, format);
			set_float(idc_time_stretch_sec, hive.elements[hive.c_index.c_stretch].sec, format);
			set_float(idc_time_relative_space_sec, hive.elements[hive.c_index.c_relative_space].sec, format);
			set_float(idc_time_absolute_space_sec, hive.elements[hive.c_index.c_absolute_space].sec, format);
			set_int(idc_move_vert_layer, hive.move_vert_layer);

			return TRUE;
		}

		//
		// コントロールでコンフィグを更新します。
		//
		virtual BOOL on_from_ui() override
		{
			MY_TRACE_FUNC("");

			get_check(idc_flag_use_cursor_frame, hive.flag_use_cursor_frame);
			get_float(idc_time_shift_sec, hive.elements[hive.c_index.c_shift].sec);
			get_float(idc_time_align_sec, hive.elements[hive.c_index.c_align].sec);
			get_float(idc_time_stretch_sec, hive.elements[hive.c_index.c_stretch].sec);
			get_float(idc_time_relative_space_sec, hive.elements[hive.c_index.c_relative_space].sec);
			get_float(idc_time_absolute_space_sec, hive.elements[hive.c_index.c_absolute_space].sec);
			get_int(idc_move_vert_layer, hive.move_vert_layer);

			return TRUE;
		}

		//
		// WM_INITDIALOGを処理します。
		//
		virtual void on_init_dialog() override
		{
		}

		//
		// WM_COMMANDを処理します。
		//
		virtual void on_command(UINT code, UINT control_id, HWND control) override
		{
			switch (control_id)
			{
			// ボタン
			case idc_shift_down: app->shift_down(); break;
			case idc_shift_up: app->shift_up(); break;
			case idc_align_left: app->align_left(); break;
			case idc_align_right: app->align_right(); break;
			case idc_stretch_left: app->stretch_left(); break;
			case idc_stretch_right: app->stretch_right(); break;
			case idc_relative_space_left: app->relative_space_left(); break;
			case idc_relative_space_right: app->relative_space_right(); break;
			case idc_absolute_space_left: app->absolute_space_left(); break;
			case idc_absolute_space_right: app->absolute_space_right(); break;
			case idc_move_vert_down: app->move_vert_down(); break;
			case idc_move_vert_up: app->move_vert_up(); break;
			case idc_fix_bpm: app->fix_bpm(); break;
			case idc_erase_midpt: app->erase_midpt(); break;

			// エディットボックス
			case idc_time_shift_sec:
			case idc_time_align_sec:
			case idc_time_stretch_sec:
			case idc_time_relative_space_sec:
			case idc_time_absolute_space_sec:
			case idc_move_vert_layer: if (code == EN_CHANGE) from_ui(); break;

			// その他
			case idc_flag_use_cursor_frame: from_ui(); break;
			}
		}
	} main_window;
}

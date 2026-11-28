#pragma once

namespace apn::arranger
{
	//
	// このクラスはコンフィグの入出力を担当します。
	//
	inline struct config_io_t : config_io_base2_t
	{
		//
		// ノードからコンフィグを読み込みます。
		//
		virtual BOOL read_node(n_json& root)
		{
			MY_TRACE_FUNC("");

			read_bool(root, "flag_use_cursor_frame", hive.flag_use_cursor_frame);
			read_real(root, "shift_time", hive.elements[hive.c_index.c_shift].sec);
			read_real(root, "align_time", hive.elements[hive.c_index.c_align].sec);
			read_real(root, "stretch_time", hive.elements[hive.c_index.c_stretch].sec);
			read_real(root, "relative_space_time", hive.elements[hive.c_index.c_relative_space].sec);
			read_real(root, "absolute_space_time", hive.elements[hive.c_index.c_absolute_space].sec);
			read_int(root, "move_vert_layer", hive.move_vert_layer);

			return __super::read_node(root);
		}

		//
		// ノードにコンフィグを書き込みます。
		//
		virtual BOOL write_node(n_json& root)
		{
			MY_TRACE_FUNC("");

			write_bool(root, "flag_use_cursor_frame", hive.flag_use_cursor_frame);
			write_real(root, "shift_time", hive.elements[hive.c_index.c_shift].sec);
			write_real(root, "align_time", hive.elements[hive.c_index.c_align].sec);
			write_real(root, "stretch_time", hive.elements[hive.c_index.c_stretch].sec);
			write_real(root, "relative_space_time", hive.elements[hive.c_index.c_relative_space].sec);
			write_real(root, "absolute_space_time", hive.elements[hive.c_index.c_absolute_space].sec);
			write_int(root, "move_vert_layer", hive.move_vert_layer);

			return __super::write_node(root);
		}
	} config_io;
}

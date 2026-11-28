#pragma once

namespace apn::arranger
{
	//
	// このクラスは他クラスから共通して使用される変数を保持します。
	//
	inline struct hive_t : hive_base_t
	{
		//
		// TRUEの場合は現在フレームを基準にします。
		//
		BOOL flag_use_cursor_frame = FALSE;

		//
		// 各要素のインデックスです。
		//
		inline static constexpr struct index_t {
			inline static constexpr size_t c_shift = 0;
			inline static constexpr size_t c_align = 1;
			inline static constexpr size_t c_stretch = 2;
			inline static constexpr size_t c_relative_space = 3;
			inline static constexpr size_t c_absolute_space = 4;
			inline static constexpr size_t c_max_size = 5;
			inline static constexpr my::Label labels[] = {
				{ c_shift, L"shift" },
				{ c_align, L"align" },
				{ c_stretch, L"stretch" },
				{ c_relative_space, L"relative_space" },
				{ c_absolute_space, L"absolute_space" },
			};
		} c_index;

		//
		// 時間要素です。
		//
		struct element_t
		{
			//
			// 主時間(秒単位)です。
			//
			double sec;
		} elements[c_index.c_max_size] =
		{
			{ 0.5 }, // アイテムをずらす量(時間)です。
			{ 0 }, // アイテムを寄せる量(時間)です。
			{ 0 }, // アイテムを伸ばす量(時間)です。
			{ 0.5 }, // 相対スペース量(時間)です。
			{ 1 }, // 絶対スペース量(時間)です。
		};

		//
		// アイテムを詰める量(レイヤー数)です。
		//
		int32_t move_vert_layer = 2;
	} hive;
}

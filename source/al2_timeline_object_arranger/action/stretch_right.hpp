#pragma once

namespace apn::arranger
{
	//
	// このクラスは指定された時間まで
	// タイムラインアイテムを右に伸ばします。
	//
	struct stretch_right_t : action_t
	{
		//
		// アクションを実行します。
		//
		virtual void execute() override
		{
			MY_TRACE_FUNC("");

			// 伸縮量(相対値)を取得します。
			auto stretch_sec = hive.elements[hive.c_index.c_stretch].sec;
			MY_TRACE_REAL(stretch_sec);

			// 基準値(時間)を取得します。
			auto base_sec_end = get_base_sec_end(bound.sec_end);
			MY_TRACE_REAL(base_sec_end);

			// レイヤーを走査します。
			for (auto& pair : layers)
			{
				// レイヤーを取得します。
				auto& layer = pair.second;
				MY_TRACE_INT(layer->layer_set);

				// 終了位置です。この位置までノードを伸ばします。
				auto sec_end = base_sec_end + stretch_sec;
				MY_TRACE_REAL(sec_end);

				// ノードを逆順に走査します。
				for (auto& node : reverse_iteration(layer->nodes))
				{
					// 選択ノードの場合は
					if (is_selected(node))
					{
						// 終了位置を変更しても範囲が不正にならない場合は
						if (node->after.sec_start < sec_end)
						{
							// 終了位置を伸ばします。
							node->after.sec_end = sec_end;
							MY_TRACE_REAL(node->after.sec_end);
						}
					}

					// 終了位置を更新します。
					sec_end = std::min(sec_end, to_sec_end(node->before.sec_start));
					MY_TRACE_REAL(sec_end);
				}
			}

			return __super::execute();
		}
	};
}

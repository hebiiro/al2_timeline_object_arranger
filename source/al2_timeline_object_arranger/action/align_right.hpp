#pragma once

namespace apn::arranger
{
	//
	// このクラスは指定された時間まで
	// タイムラインアイテムを右に詰めます。
	//
	struct align_right_t : action_t
	{
		//
		// アクションを実行します。
		//
		virtual void execute() override
		{
			MY_TRACE_FUNC("");

			// 移動値(時間)を取得します。
			auto align_sec = hive.elements[hive.c_index.c_align].sec;
			MY_TRACE_REAL(align_sec);

			// 基準位置(時間)を取得します。
			auto base_sec_end = get_base_sec_end(bound.sec_end);
			MY_TRACE_REAL(base_sec_end);

			// レイヤーを走査します。
			for (auto& pair : layers)
			{
				// レイヤーを取得します。
				auto& layer = pair.second;
				MY_TRACE_INT(layer->layer_set);

				// 終了位置です。この位置までノードを詰めます。
				auto sec_end = base_sec_end + align_sec;
				MY_TRACE_REAL(sec_end);

				// ノードを逆順に走査します。
				for (auto& node : reverse_iteration(layer->nodes))
				{
					// 選択ノードの場合は
					if (is_selected(node))
					{
						// 終了位置まで詰めます。
						auto range = node->before.sec_end - node->before.sec_start;
						node->after.sec_start = sec_end - range;
						node->after.sec_end = sec_end;
						MY_TRACE_REAL(node->after.sec_start);
						MY_TRACE_REAL(node->after.sec_end);

						// 終了位置を更新します。
						sec_end = to_sec_end(node->after.sec_start);
						MY_TRACE_REAL(sec_end);
					}
				}
			}

			return __super::execute();
		}
	};
}

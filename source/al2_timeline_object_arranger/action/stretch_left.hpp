#pragma once

namespace apn::arranger
{
	//
	// このクラスは指定された時間まで
	// タイムラインアイテムを左に伸ばします。
	//
	struct stretch_left_t : action_t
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

			// 基準位置(時間)を取得します。
			auto base_sec_start = get_base_sec_start(bound.sec_start);
			MY_TRACE_REAL(base_sec_start);

			// レイヤーを走査します。
			for (auto& pair : layers)
			{
				// レイヤーを取得します。
				auto& layer = pair.second;
				MY_TRACE_INT(layer->layer_set);

				// 開始位置です。この位置までノードを伸ばします。
				auto sec_start = base_sec_start - stretch_sec;
				MY_TRACE_REAL(sec_start);

				// ノードを走査します。
				for (auto& node : layer->nodes)
				{
					// 選択ノードの場合は
					if (is_selected(node))
					{
						// 開始位置を変更しても範囲が不正にならない場合は
						if (node->after.sec_end > sec_start)
						{
							// 開始位置を伸ばします。
							node->after.sec_start = sec_start;
							MY_TRACE_REAL(node->after.sec_start);
						}
					}

					// 開始位置を更新します。
					sec_start = std::max(sec_start, to_sec_start(node->before.sec_end));
					MY_TRACE_REAL(sec_start);
				}
			}

			return __super::execute();
		}
	};
}

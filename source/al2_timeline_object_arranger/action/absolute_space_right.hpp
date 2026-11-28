#pragma once

namespace apn::arranger
{
	//
	// このクラスは指定された間隔(絶対値)が空くように
	// タイムラインアイテムを右に向かって配置します。
	//
	struct absolute_space_right_t : action_t
	{
		//
		// アクションを実行します。
		//
		virtual void execute() override
		{
			MY_TRACE_FUNC("");

			// ずらす量(時間)を取得します。
			auto shift_sec = hive.elements[hive.c_index.c_absolute_space].sec;
			MY_TRACE_REAL(shift_sec);

			// 基準位置(時間)を取得します。
			auto base_sec_start = get_base_sec_start(bound.sec_start);
			MY_TRACE_REAL(base_sec_start);

			// レイヤーを走査します。
			for (auto& pair : layers)
			{
				// レイヤーを取得します。
				auto& layer = pair.second;

				// 移動幅です。
				auto amplitude = 0;

				// ノードを走査します。
				for (auto& node : layer->nodes)
				{
					// 選択ノードの場合は
					if (is_selected(node))
					{
						MY_TRACE_INT(amplitude);

						// 位置をずらします。
						auto range = node->before.sec_end - node->before.sec_start;
						node->after.sec_start = base_sec_start + shift_sec * amplitude;
						node->after.sec_end = base_sec_start + shift_sec * amplitude + range;

						MY_TRACE_REAL(node->after.sec_start);
						MY_TRACE_REAL(node->after.sec_end);

						// 移動幅を増やします。
						amplitude++;
					}
				}
			}

			return __super::execute();
		}
	};
}

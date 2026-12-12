UPDATE `acore_string`
SET `content_default` =
        '  Auctions: no active auctions or bids, or cross-faction auction house enabled [OK]',
    `locale_koKR` =
        '  경매: 활성 경매 또는 입찰 없음, 또는 교차 진영 경매장 허용됨 [OK]',
    `locale_frFR` =
        '  Enchères : aucune enchère ni offre active, ou hôtel des ventes cross-faction activé [OK]',
    `locale_deDE` =
        '  Auktionen: keine aktiven Auktionen oder Gebote, oder fraktionsübergreifendes Auktionshaus aktiviert [OK]',
    `locale_zhCN` =
        '  拍卖：没有活跃的拍卖或出价，或已启用跨阵营拍卖行 [OK]',
    `locale_zhTW` =
        '  拍賣：沒有活躍的拍賣或出價，或已啟用跨陣營拍賣場 [OK]',
    `locale_esES` =
        '  Subastas: sin subastas ni pujas activas, o casa de subastas cross-facción habilitada [OK]',
    `locale_esMX` =
        '  Subastas: sin subastas ni pujas activas, o casa de subastas cross-facción habilitada [OK]',
    `locale_ruRU` =
        '  Аукционы: нет активных аукционов или ставок, или межфракционный аукцион включен [OK]'
WHERE `entry` = 30121;

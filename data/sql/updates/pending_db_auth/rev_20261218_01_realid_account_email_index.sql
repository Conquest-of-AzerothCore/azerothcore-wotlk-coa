-- Real ID friends (docs/coa/realid-friends.md): invites by email look accounts up with `email` = ?.
SELECT IF(
    EXISTS(SELECT 1 FROM `information_schema`.`statistics` WHERE `table_schema` = DATABASE()
        AND `table_name` = 'account' AND `index_name` = 'email'),
    'DO 0',
    'ALTER TABLE `account` ADD KEY `email` (`email`)') INTO @realid_account_email_sql;
PREPARE realid_account_email FROM @realid_account_email_sql;
EXECUTE realid_account_email;
DEALLOCATE PREPARE realid_account_email;
